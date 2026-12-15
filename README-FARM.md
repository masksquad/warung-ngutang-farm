# Warung Ngutang — GitHub farm package

Episode: "Ngutang di Warung 3 Tahun, Kasih Amplop" — 720x1280, 24fps,
1306 frames, 54.427s. C++ scene (style #573 adaptation), audio mix +
word-by-word subtitle track included. Self-contained.

## Upload (main agent, browser, account masksquad, PUBLIC repo)
1. Create public repo, e.g. `warung-ngutang-farm` (no README/gitignore).
2. Upload every file below preserving paths. Build the browser file-grant
   list from a fresh `find` of this directory, never from memory.
   If the web uploader drops `.github/`, create the workflow via
   Actions tab -> New workflow -> paste `.github/workflows/render.yml`.
3. Push to main triggers workflow `render-warung-ngutang` (also
   workflow_dispatch). One clean run only — masksquad is flagged,
   do not hammer with repeated runs/pushes.
4. 12 chunk jobs render in parallel (~109 frames each, est. 11-15 min),
   then assemble job overlays subtitles + muxes audio and verifies
   1306 frames. Download artifact `warung-ngutang-FINAL`
   (warung-ngutang-FINAL.mp4).
5. Verify MP4 (720x1280, 24fps, 1306 frames, ~54.4s, audio present),
   spot-check frames vs contact sheet, then publish per
   ../publish-copy.md (YouTube Shorts MikorokuWp + TikTok @mikoroku).

## Files
- .github/workflows/render.yml — 12 chunk jobs + assemble
- scripts/render_chunk.sh — compile g++ + render range + encode chunk
- scripts/assemble.sh — concat + subtitle overlay y=880 + audio mux + verify
- src/144/{main.cpp,episode.hpp,warung.hpp,bakery.hpp,gate.hpp,stage.hpp}
- episode-audio.wav — final mix -14.34 LUFS, TP -1.24 dBTP
- subs/subtitle-track.mov — alpha word-by-word subtitle strip 720x300
- timeline.json — word/shot/gap timing lock
