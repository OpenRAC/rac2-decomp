#include "common.h"
#include "structs/camera.h"
#include "units.h"
#include "enums/level.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/render.h"

extern char g_str_ribbon_error_a[], g_str_ribbon_error_b[];
typedef struct {
    char x[10];
} Sequence;
extern Sequence g_ribbon_sequence;
extern int g_current_map_index;
extern float g_ribbon_duration __attribute__((sda));
extern CameraSystem g_camera_l06;
extern void STUB_printf(char *, ...);
extern void gfx_draw_ribbon_effect_l06(void);
typedef struct {
    float radius;
    int count;
    float step;
    int valid;
    u8 order[0x20];
    int effect;
    int timer;
} RibbonEffectData;


extern char g_str_ripple_error_a[], g_str_ripple_error_b[];
extern Sequence g_ribbon_variant_sequence;
extern float g_ripple_fade_duration __attribute__((sda));
extern void gfx_draw_ripple_grid(void);

/* Updates obj class 1067, a flowing ribbon of glowing strips. It picks a random order for the strips, plays a hum, and starts drawing the ribbon when the player is near. */
void ribbon_effect_update(Moby *obj) {
    RibbonEffectData *data = obj->pvars;
    /* State 0's shuffle and state 2's sphere share their temporary storage. */
    union {
        Sequence seq;
        VecQuad q;
        float f[4];
    } buffer;
    if (data->valid == -1) {
        STUB_printf(g_str_ribbon_error_a);
        STUB_printf(g_str_ribbon_error_b, obj->uid);
        DeleteMoby(obj);
    }
    switch (obj->state) {
    case 0: {
        int i, j, k;
        float sphere_radius;
        if (g_current_map_index == LEVEL_HRUGIS_CLOUD &&g_hero.vehicle_mode == HERO_AS_CLANK) {
            DeleteMoby(obj);
            break;
        }
        buffer.seq = g_ribbon_sequence;
        for (i = 0; i < 10; i++) {
            for (j = 0; j < math_random_int_below(9); j++) {
                u8 tmp = buffer.seq.x[j + 1];
                buffer.seq.x[j + 1] = buffer.seq.x[j];
                buffer.seq.x[j] = tmp;
            }
        }
        for (k = 0; k < data->count; k++)
            data->order[k] = buffer.seq.x[k];
        sphere_radius = FastAddRotations(obj->rot[2], DEG(90));
        obj->update_dist = 0x60;
        obj->state = 1;
        obj->rot[2] = sphere_radius;
        data->effect = -1;
        data->timer = FloatToInt(g_ribbon_duration * 60.0f);
        obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        break;
    }
    case 1: {
        float sphere_radius, half_height;
        float sphere[4];
        sphere_radius = data->radius * 0.5f;
        half_height = (float)data->count * data->step * 0.5f;
        vec_copy(sphere, obj->position);
        sphere[2] += half_height;
        sphere[3] = square_root(half_height * half_height + sphere_radius * sphere_radius);
        if (fast_vec_dist(obj->position, g_camera_l06.pos) < 80.0f) {
            if ((float)fast_bsphere_check(sphere, 80.0f) >= 0.0f)
                gfx_add_draw_callback_third(gfx_draw_ribbon_effect_l06, obj);
        }
        if (!snd_is_voice_playing_for_owner(obj, data->effect))
            data->effect = PlayMobySound(0, 4, obj);
        break;
    }
    case 2: {
        int i;
        float sphere_radius, half_height;
        fast_dec_word_timer(&data->timer);
        i = data->effect;
        if (i != -1) {
            VoicePoolRow *sound_effect = VOICE_ROW(i);
            if ((char *)sound_effect->voice.moby == obj && sound_effect->voice.state)
                snd_stop_voice(i);
        }
        data->effect = -1;
        sphere_radius = data->radius * 0.5f;
        half_height = (float)data->count * data->step * 0.5f;
        buffer.q = *(VecQuad *)obj->position;
        buffer.f[2] += half_height;
        buffer.f[3] = square_root(half_height * half_height + sphere_radius * sphere_radius);
        if (fast_vec_dist(obj->position, g_camera_l06.pos) < 80.0f &&
            (float)fast_bsphere_check(&buffer, 80.0f) >= 0.0f)
            gfx_add_draw_callback_third(gfx_draw_ribbon_effect_l06, obj);
        break;
    }
    }
}

/* Updates obj class 2208, another flowing ribbon of glowing strips. It works like the first one but uses its own settings and drawing. */
void ribbon_effect_update_variant(Moby *obj) {
    RibbonEffectData *data = obj->pvars;
    /* State 0's shuffle and state 2's sphere share their temporary storage. */
    union {
        Sequence seq;
        VecQuad q;
        float f[4];
    } buffer;
    if (data->valid == -1) {
        STUB_printf(g_str_ripple_error_a);
        STUB_printf(g_str_ripple_error_b, obj->uid);
        DeleteMoby(obj);
    }
    switch (obj->state) {
    case 0: {
        int i, j, k;
        float sphere_radius;
        if (g_current_map_index == LEVEL_HRUGIS_CLOUD &&g_hero.vehicle_mode == HERO_AS_CLANK) {
            DeleteMoby(obj);
            break;
        }
        buffer.seq = g_ribbon_variant_sequence;
        for (i = 0; i < 10; i++) {
            for (j = 0; j < math_random_int_below(9); j++) {
                u8 tmp = buffer.seq.x[j + 1];
                buffer.seq.x[j + 1] = buffer.seq.x[j];
                buffer.seq.x[j] = tmp;
            }
        }
        for (k = 0; k < data->count; k++)
            data->order[k] = buffer.seq.x[k];
        sphere_radius = FastAddRotations(obj->rot[2], DEG(90));
        obj->update_dist = 0xFF;
        obj->state = 1;
        obj->rot[2] = sphere_radius;
        data->effect = -1;
        data->timer = FloatToInt(g_ripple_fade_duration * 60.0f);
        obj->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        break;
    }
    case 1: {
        float sphere_radius, half_height;
        float sphere[4];
        sphere_radius = data->radius * 0.5f;
        half_height = (float)data->count * data->step * 0.5f;
        vec_copy(sphere, obj->position);
        sphere[2] += half_height;
        sphere[3] = square_root(half_height * half_height + sphere_radius * sphere_radius);
        if (fast_vec_dist(obj->position, g_camera_l06.pos) < 80.0f) {
            if ((float)fast_bsphere_check(sphere, 80.0f) >= 0.0f)
                gfx_add_draw_callback_third(gfx_draw_ripple_grid, obj);
        }
        if (!snd_is_voice_playing_for_owner(obj, data->effect))
            data->effect = PlayMobySound(0, 4, obj);
        break;
    }
    case 2: {
        int i;
        float sphere_radius, half_height;
        fast_dec_word_timer(&data->timer);
        i = data->effect;
        if (i != -1) {
            VoicePoolRow *sound_effect = VOICE_ROW(i);
            if ((char *)sound_effect->voice.moby == obj && sound_effect->voice.state)
                snd_stop_voice(i);
        }
        data->effect = -1;
        sphere_radius = data->radius * 0.5f;
        half_height = (float)data->count * data->step * 0.5f;
        buffer.q = *(VecQuad *)obj->position;
        buffer.f[2] += half_height;
        buffer.f[3] = square_root(half_height * half_height + sphere_radius * sphere_radius);
        if (fast_vec_dist(obj->position, g_camera_l06.pos) < 80.0f &&
            (float)fast_bsphere_check(&buffer, 80.0f) >= 0.0f)
            gfx_add_draw_callback_third(gfx_draw_ripple_grid, obj);
        break;
    }
    }
}
