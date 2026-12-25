import { deflateSync, inflateSync, crc32 } from "node:zlib";

/** Cuts away what is empty around a picture, and packs it better. `edge` is how many dots at the top and the left never count, or 0 to
 * keep the whole picture. `border` is how many empty dots stay around it. It reads only what `ui` writes: eight bits for red, green, blue and alpha. */
export function cropped(png: Buffer, edge: number, border = 0): Buffer {
  const [width, height] = [png.readUInt32BE(16), png.readUInt32BE(20)];
  if (png.readUInt32BE(24) !== 0x08060000) throw new Error("another kind of PNG");
  const packed: Buffer[] = [];
  for (let at = 8; at < png.length; at += 12 + png.readUInt32BE(at)) if (png.toString("latin1", at + 4, at + 8) === "IDAT") packed.push(png.subarray(at + 8, at + 8 + png.readUInt32BE(at)));
  const rows = inflateSync(Buffer.concat(packed)), step = width * 4 + 1;
  // Each row says how its bytes were made from the dot on the left, the one above, or both.
  for (let y = 0; y < height; y++) for (let at = y * step + 1, i = 0; i < width * 4; i++) {
    const a = i < 4 ? 0 : rows[at + i - 4], b = y ? rows[at + i - step] : 0, c = i < 4 || !y ? 0 : rows[at + i - step - 4];
    rows[at + i] += [0, a, b, (a + b) >> 1, nearest(a, b, c)][rows[y * step]];
  }
  const dot = (x: number, y: number) => y * step + 1 + x * 4;

  let [left, top, right, bottom] = edge ? [width, height, 0, 0] : [0, 0, width, height];
  const empty = dot(width - 1, height - 1);
  if (edge) for (let y = edge; y < height; y++) for (let x = edge; x < width; x++) {
    const at = dot(x, y);
    if (Math.abs(rows[at] - rows[empty]) + Math.abs(rows[at + 1] - rows[empty + 1]) + Math.abs(rows[at + 2] - rows[empty + 2]) < 9) continue;
    left = Math.min(left, x), top = Math.min(top, y), right = Math.max(right, x + 1), bottom = Math.max(bottom, y + 1);
  }
  if (right <= left) throw new Error("the picture is empty");
  left = Math.max(0, left - border), top = Math.max(0, top - border), right = Math.min(width, right + border), bottom = Math.min(height, bottom + border);
  // Two dots are one point, so both sizes are even. At the end of the picture, the missing dot comes from the other side.
  if ((right - left) % 2) right < width ? right++ : left--;
  if ((bottom - top) % 2) bottom < height ? bottom++ : top--;

  const [w, h] = [right - left, bottom - top];
  const colors = new Map<number, number>(), indexed = Buffer.alloc((w + 1) * h), plain = Buffer.alloc((w * 3 + 1) * h);
  for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) {
    const color = rows.readUIntBE(dot(left + x, top + y), 3);
    if (!colors.has(color)) colors.set(color, colors.size);
    indexed[y * (w + 1) + 1 + x] = colors.get(color)!;
    plain.writeUIntBE(color, y * (w * 3 + 1) + 1 + x * 3, 3);
  }
  const few = colors.size <= 256;
  const head = Buffer.alloc(13);
  head.writeUInt32BE(w, 0), head.writeUInt32BE(h, 4), head.set([8, few ? 3 : 2, 0, 0, 0], 8);
  const palette = Buffer.alloc(colors.size * 3);
  for (const [color, i] of colors) if (few) palette.writeUIntBE(color, i * 3, 3);
  return Buffer.concat([png.subarray(0, 8), chunk("IHDR", head), ...(few ? [chunk("PLTE", palette)] : []), chunk("IDAT", deflateSync(few ? indexed : plain, { level: 9 })), chunk("IEND", Buffer.alloc(0))]);
}

/** The one that is closest to `a + b - c`. PNG calls it Paeth. */
function nearest(a: number, b: number, c: number): number {
  const [toA, toB, toC] = [Math.abs(b - c), Math.abs(a - c), Math.abs(a + b - 2 * c)];
  return toA <= toB && toA <= toC ? a : toB <= toC ? b : c;
}

function chunk(name: string, data: Buffer): Buffer {
  const body = Buffer.concat([Buffer.from(name, "latin1"), data]), all = Buffer.alloc(body.length + 8);
  all.writeUInt32BE(data.length, 0), all.set(body, 4), all.writeUInt32BE(crc32(body), body.length + 4);
  return all;
}
