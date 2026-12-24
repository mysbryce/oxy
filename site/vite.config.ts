import { reactRouter } from "@react-router/dev/vite";
import babel from "@rolldown/plugin-babel";
import { reactCompilerPreset } from "@vitejs/plugin-react";
import { defineConfig } from "vite";

export default defineConfig({
  plugins: [reactRouter(), babel({ presets: [reactCompilerPreset()] })],
  build: { assetsInlineLimit: 0 }, // a font inside the style comes too late for `font-display: optional`
  server: { fs: { allow: [".."] } }, // the icon and the banner are in `brand/`
});
