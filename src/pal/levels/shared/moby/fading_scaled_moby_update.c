#include "common.h"
#include "pvars/fading_scaled.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

extern u8 g_music_stream_state[];
extern int coll_sweep_from_object(void *, void *, int, f32, f32, f32, int, int, int);

/* Halves whatever the two floats say, doubles it back, rescales it by the
 * controller's rate, then hands the result to the placement call as the alpha;
 * the controller's counter also drives the byte at +0x23 (a 127/40 ramp). */
/* Per-frame update for moby class 1427: rescales the object, fades it in with a timer, places an effect on it and removes it when the timer ends. */
void fading_scaled_moby_update_pal(u8 *moby) {
    Moby *obj = moby;
    u8 *class_data = obj->pclass;
    FadingScaledVars *vars = obj->pvars;
    Hero *resident;
    f32 scale;
    int timer;

    scale = obj->scale / *(f32 *)(class_data + 0x24) * 0.5f;
    scale += vars->scroll;
    obj->scale = scale + scale;
    obj->scale = obj->scale * *(f32 *)(class_data + 0x24);
    timer = vars->timer;
    if (timer < 0x21) obj->alpha = timer * 127 / 33;
    resident = &g_hero;
    coll_sweep_from_object(resident->moby, obj->position, 0x30000, scale,
                  (f32)FloatToInt(vars->alpha), 1.0f, 0, 1, 0);
    if (fast_dec_word_timer(&vars->timer))
        DeleteMoby(obj);
}
