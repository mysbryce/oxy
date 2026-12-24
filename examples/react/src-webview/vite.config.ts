import react from "@vitejs/plugin-react";
import { defineConfig } from "vite";

// The port is the one in `devUrl` in src-oxy/oxy.json.
export default defineConfig({ plugins: [react()], server: { port: 5173, strictPort: true } });
