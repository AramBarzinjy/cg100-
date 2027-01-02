#define EXAM_LOCK 1
/* Build define: compile the Exam-mode LockMode overlay into CGOS.g3a. */
/* lockmode.h -- OS-level Exam-mode LockMode overlay (cg100+).
 * Drawn always-on, on TOP of every app/game and of cg100+ itself: we draw onto
 * gint_vram at the very top of dupdate() (lib/panel.c). Each app already drew
 * its frame into VRAM before dupdate() runs, so this overlay sits over the live
 * frame -- the real-exam-mode-shows-through model, not a mockup. Apps keep working
 * underneath; nothing is disabled.
 * Timing (Casio official spec, ~12h then auto-off):
 *   Stage 1  0..15min        R box ON0.5s/OFF0.5s (~1Hz)
 *   Stage 2  15min..~11.5h   R box ON3s/OFF3s (slow)
 *   Stage 3  last ~30min      R slow + magenta border flashes too
 * Magenta = CASIO Line-Color-4 (UK Exam Mode) = RGB565 0xF81F (#FF00FF),
 * captured from this repo own theme.c, not the color-shifted photo. */
#include "cg.h"
#ifndef LOCKMODE_H
#define LOCKMODE_H
/* Self-contained: define locally so the overlay builds on either gint include path. */
#ifndef EXAM_RGB
#define EXAM_RGB(r, g, b) C_RGB(r, g, b)
#endif
#ifndef DWIDTH
#define DWIDTH 396
#endif
#ifndef DHEIGHT
#define DHEIGHT 224
#endif
#define EXAM_MAGENTA 0xF81F
#define EXAM_MAGENTA_RGB EXAM_RGB(31, 0, 31)
enum lockstage { LOCK_STAGE1, LOCK_STAGE2, LOCK_STAGE3 };
extern bool exam_lock; extern bool os_extras; extern bool lockmode_on_home;
void lockmode_draw_R(uint16_t *vram, bool on);
void lockmode_draw_border(uint16_t *vram);
void lockmode_draw_exam_icon(void);
void lockmode_draw(void);
#endif /* LOCKMODE_H */
