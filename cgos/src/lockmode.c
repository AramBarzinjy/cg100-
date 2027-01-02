#include "lockmode.h"

/* Exam-mode state. exam_enter()/exam_leave() (apps.c HOME toggle) set/clear it;
 * cleared again at GO_HOME. Host guard: invisible when host APIs absent. */
bool exam_lock = false;
/* os_extras is defined exactly once (apps.c); extern-declared via lockmode.h. */
/* Set by apps.c when the active screen is the HOME grid (gates the Exam icon). */
bool lockmode_on_home = false;

/* Durations (ms since cg_init()). */
#define LOCK_TOTAL_MS   (12u*60u*60u*1000u)
#define LOCK_STAGE1_END (15u*60u*1000u)
#define LOCK_STAGE2_END (11u*60u*60u*1000u + 30u*60u*1000u)

static enum lockstage lock_stage(uint32_t t)
{
    if (t < LOCK_STAGE1_END) return LOCK_STAGE1;
    if (t < LOCK_STAGE2_END) return LOCK_STAGE2;
    return LOCK_STAGE3;
}

static uint32_t lock_on_ms(enum lockstage s)
{
    return (s == LOCK_STAGE1) ? 500u : 3000u;
}

static bool r_on_now(uint32_t t)
{
    enum lockstage s = lock_stage(t);
    uint32_t start = (s == LOCK_STAGE1) ? 0u
                     : (s == LOCK_STAGE2 ? LOCK_STAGE1_END : LOCK_STAGE2_END);
    uint32_t el = t - start;
    uint32_t cyc = el % (lock_on_ms(s) + lock_on_ms(s));
    return cyc < lock_on_ms(s);
}

void lockmode_draw_R(uint16_t *vram, bool on)
{
    /* R box, top-right corner, white on magenta. ~40x24 px. */
    int x = DWIDTH - 64, y = 6;
    drect(x, y, 40, 24, EXAM_MAGENTA_RGB);
    drect(x + 8, y + 3, 24, 18, EXAM_RGB(255,255,255));
}

void lockmode_draw_border(uint16_t *vram)
{
    uint32_t t = cg_ms();
    enum lockstage s = lock_stage(t);
    bool border_flash = (s == LOCK_STAGE3 && (t / 600u) % 2u == 0u);
    uint16_t c = border_flash ? EXAM_RGB(255,0,255) : EXAM_MAGENTA_RGB;
    int W = DWIDTH, H = DHEIGHT, th = 3;
    drect(0, 0, W, th, c);     /* top    */
    drect(0, H - th, W, H, c); /* bottom */
    drect(0, 0, th, H, c);     /* left   */
    drect(W - th, 0, W, H, c); /* right  */
}

void lockmode_draw_exam_icon(void)
{
    if (!exam_lock || !os_extras || !lockmode_on_home) return;
    static bool drawn = false;
    if (drawn) return;
    drawn = true;
    int gx = DWIDTH - 96, gy = DHEIGHT - 48;
    drect(gx, gy, 72, 36, EXAM_MAGENTA_RGB);
    drect(gx + 12, gy + 12, 48, 12, EXAM_RGB(255,255,255));
}

void lockmode_draw(void)
{
#if EXAM_LOCK && exam_lock && os_extras
    uint16_t *v = gint_vram;
    lockmode_draw_R(v, r_on_now(cg_ms()));
    lockmode_draw_border(v);
    lockmode_draw_exam_icon();
#endif
}
