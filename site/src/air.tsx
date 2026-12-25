import { useEffect, useRef } from "react";

const BAYER = [0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5];

/** How much light a dot gets, from 0 to 1. `wide` says that the drawing has room beside the text. */
type Light = (x: number, y: number) => number;

/** The air above a horizon. */
export function air(w: number, h: number, wide: boolean): Light {
  const sky = h * (wide ? 0.17 : 0.07); // in one column, the light stays below the text
  const r = Math.max(w, 300) * 1.1, cx = w * 0.72, cy = h * 0.8 + r;
  return (x, y) => {
    const up = r - Math.hypot(x - cx, y - cy);
    const side = Math.exp(-(((x - cx) / (w * (x < cx ? 0.27 : 0.6))) ** 2));
    return up > 0 ? Math.exp(-up / 5) * 0.55 * side : Math.exp(up / sky) * side;
  };
}

/** A picture in dots of the theme's blues. */
export function Dots({ light }: { light: (w: number, h: number, wide: boolean) => Light }) {
  const canvas = useRef<HTMLCanvasElement>(null);
  useEffect(() => {
    const picture = canvas.current!;
    const style = getComputedStyle(document.documentElement);
    const ramp = ["primary-pressed", "primary", "primary-hover", "accent"].map((name) => {
      const hex = style.getPropertyValue(`--${name}`).trim();
      return [1, 3, 5].map((i) => parseInt(hex.slice(i, i + 2), 16));
    });
    const paint = () => {
      const w = (picture.width = Math.ceil(picture.clientWidth / 3)), h = (picture.height = Math.ceil(picture.clientHeight / 3));
      if (!w || !h) return;
      const context = picture.getContext("2d")!, image = context.createImageData(w, h);
      const at = light(w, h, picture.clientWidth > 1080);
      for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) {
        const level = Math.floor(at(x, y) * 4 + BAYER[(y % 4) * 4 + (x % 4)] / 16 - 0.04);
        if (level > 0) image.data.set([...ramp[Math.min(level, 4) - 1], 255], (y * w + x) * 4);
      }
      context.putImageData(image, 0, 0);
    };
    const size = new ResizeObserver(paint);
    size.observe(picture);
    return () => size.disconnect();
  }, [light]);
  return <canvas id="air" ref={canvas} aria-hidden="true" />;
}
