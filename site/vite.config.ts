import react from '@vitejs/plugin-react';
import { defineConfig } from 'vite';

// GitHub Pages serves the site at /<repo>/. BASE_PATH overrides it (use "/" for a custom domain).
const repo = process.env.GITHUB_REPOSITORY?.split('/')[1] ?? 'GrindStuck';

export default defineConfig({
  base: process.env.BASE_PATH ?? `/${repo}/`,
  plugins: [react()],
  build: { chunkSizeWarningLimit: 1200 },
});
