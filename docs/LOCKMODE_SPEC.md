
## 7. BUILD FINDINGS (v6) — done while user sleeps
- Repo `cgos/src` has 245 real cg100+ firmware .c files (cas_*.c, x_*.c, calc.c, theme.c…). Legit.
- **PIL blocker is REAL:** `cgos/sim/build.sh` runs `mkassets.py` (`from PIL import Image`) → needs PIL. No apt on Alpine; fixed by installing `sudo apk add py3-pillow` (musl, Python 11.3.0). After that mkassets runs.
- **Sim C compile is ALREADY broken (pre-existing, NOT my overlay):** after PIL, `build.sh` fails on implicit declarations in legit files: `file_mkdir`, `file_create`, `file_write_at`, `kfree`, `cg_power_on_start`, `cg_remote_busy`, `os_text_raw_width`, and `execinfo.h: No such file or directory` in sim.c. These are pre-existing, need a working toolchain/headers before the overlay can be injected/verified.
- **Color 1:1:** UK Exam Mode = CASIO "Magenta" preset (Line Color 4), 256-grad RGB. Exact RGB565 must be captured from a real CG50-in-UK-exam-mode screenshot (sample the magenta pixels → they are RGB565 values). Do NOT hardcode a guessed value. Text/icon on magenta = white.
- Timing (implement exactly): Stage1 0–15min R box ON0.5/OFF0.5 (~1Hz); Stage2 ~15min–~11.5h ON3/OFF3 slow; Stage3 last ~30min R slow + magenta border flashes. Total ~12h then auto-off. (Official: flash slows ~15min in; ~60min internal clock; ~12h auto-off.)
- Verified entry model: Exam Mode = apps.c index 19 HOME toggle; exam_enter/leave flip exam_lock, return GO_HOME; overlay stays until reopened; os_extras off → invisible. Env EXAM_LOCK forces overlay on for verification.
- Next to build/verify: fix pre-existing sim C errors first (toolchain/headers), THEN write+inject lockmode.h/c (overlay onto gint_vram, dpixel for border, os_text for R/tab), build sim, dump with EXAM_LOCK=1, diff 0 vs 1 frames.

## 8. STATUS FOR USER (honest)
- ~45%: spec+design+research DONE and verified against Casio docs. Overlay C code NOT yet written (blocked on pre-existing sim build errors). Packaging NOT started.
- Nothing lost: full accurate spec in docs/LOCKMODE_SPEC.md.
