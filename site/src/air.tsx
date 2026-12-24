import { useEffect, useRef } from "react";

const BAYER = [0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5];

/** The air above a horizon, in dots of the theme's blues. */
export function Air() {
  const canvas = useRef<HTMLCanvasElement>(null);
  useEffect(() => {
    const air = canvas.current!;
    const style = getComputedStyle(document.documentElement);
    const ramp = ["primary-pressed", "primary", "primary-hover", "accent"].map((name) => {
      const hex = style.getPropertyValue(`--${name}`).trim();
      return [1, 3, 5].map((i) => parseInt(hex.slice(i, i + 2), 16));
    });
    const paint = () => {
      const w = (air.width = Math.ceil(air.clientWidth / 3)), h = (air.height = Math.ceil(air.clientHeight / 3));
      if (!w || !h) return;
      const context = air.getContext("2d")!, image = context.createImageData(w, h);
      const sky = h * (air.clientWidth > 1080 ? 0.17 : 0.07); // in one column, the light stays below the text
      const r = Math.max(w, 300) * 1.1, cx = w * 0.72, cy = h * 0.8 + r;
      for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) {
        const up = r - Math.hypot(x - cx, y - cy);
        const side = Math.exp(-(((x - cx) / (w * (x < cx ? 0.27 : 0.6))) ** 2));
        const light = up > 0 ? Math.exp(-up / 5) * 0.55 * side : Math.exp(up / sky) * side;
        const level = Math.floor(light * 4 + BAYER[(y % 4) * 4 + (x % 4)] / 16 - 0.04);
        if (level > 0) image.data.set([...ramp[Math.min(level, 4) - 1], 255], (y * w + x) * 4);
      }
      context.putImageData(image, 0, 0);
    };
    const size = new ResizeObserver(paint);
    size.observe(air);
    return () => size.disconnect();
  }, []);
  return <canvas id="air" ref={canvas} aria-hidden="true" />;
}
