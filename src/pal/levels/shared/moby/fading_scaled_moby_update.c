#include "common.h"
#include "pvars/fading_scaled.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

extern int coll_sweep_from_object(void *, void *, int, f32, f32, f32, int, int, int);

/* Halves whatever the two floats say, doubles it back, rescales it by the
 * controller's rate, then hands the result to the placement call as the alpha;
 * the controller's counter also drives the byte at +0x23 (a 127/40 ramp). */
/* Per-frame update for moby class 1427: rescales the object, fades it in with a timer, places an effect on it and removes it when the timer ends. */
void fading_scaled_moby_update_pal(u8 *moby) {
    Moby *obj = moby;
    MobyClass *sub = obj->pclass;
    FadingScaledVars *ctl = obj->pvars;
    f32 v;
    int n;

    v = obj->scale / sub->scale * 0.5f;
    v += ctl->scroll;
    obj->scale = v + v;
    obj->scale = obj->scale * sub->scale;
    n = ctl->timer;
    if (n < 0x21) obj->alpha = n * 127 / 33;
    coll_sweep_from_object(g_hero.moby, obj->position, 0x30000, v,
                  (f32)FloatToInt(ctl->alpha), 1.0f, 0, 1, 0);
    if (fast_dec_word_timer(&ctl->timer))
        DeleteMoby(obj);
}
