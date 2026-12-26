#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
typedef unsigned int Quad __attribute__((mode(TI)));
extern char g_str_ribbon_error_a[], g_str_ribbon_error_b[];
typedef struct {
    char x[10];
} Sequence;
extern Sequence g_ribbon_sequence;
extern int g_current_map_index;
extern float g_ribbon_duration __attribute__((sda));
extern char g_hero_l06_position[];
typedef struct {
    u8 pad[0x74];
    u8 active;
    u8 pad75[0x13];
    char *owner;
} Effect;
extern u8 g_sound_state[];
extern void STUB_printf(char *, ...);
extern void DeleteMoby(char *);
extern int math_random_int_below(int);
extern float FastAddRotations(float, float);
extern int FloatToInt(float);
extern float square_root(float);
extern float fast_vec_dist(void *, void *);
extern int fast_bsphere_check(void *, float);
extern void gfx_add_draw_callback_third(void *, void *);
extern void gfx_draw_ripple_grid_pal(void);
extern int snd_is_voice_playing_for_owner(void *, int);
extern int PlayMobySound(int, int, void *);
extern int fast_dec_word_timer(void *);
extern void snd_stop_voice(int);
typedef struct {
    float radius;
    int count;
    float step;
    int valid;
    u8 order[0x20];
    int effect;
    int timer;
} Data;
typedef struct {
    char pad0[0x20];
    u8 state;
    char pad21[0xF];
    u8 mode;
    char pad31[3];
    u16 flags;
    char pad36[0x32];
    Data *data;
    char pad6C[0x8C];
    float angle;
} Object;
extern Sequence g_ribbon_variant_sequence;

/* Ribbon sequence object: shuffles a random order of its steps, then while the hero is in range it draws the ribbon and loops its sound. */
void ribbon_sequence_update_pal(Moby *obj) {
    Object *moby = (Object *)obj;
    Data *data = moby->data;
    /* State 0's shuffle and state 2's sphere share their temporary storage. */
    union {
        Sequence seq;
        Quad q;
        float f[4];
    } buffer;
    if (data->valid == -1) {
        STUB_printf(g_str_ribbon_error_a);
        STUB_printf(g_str_ribbon_error_b, obj->uid);
        DeleteMoby(obj);
    }
    switch (moby->state) {
    case 0: {
        int i, j, k;
        float angle;
        if (g_current_map_index == 10 && g_hero.vehicle_mode == HERO_AS_CLANK) {
            DeleteMoby(obj);
            break;
        }
        buffer.seq = g_ribbon_sequence;
        for (i = 0; i < 10; i++) {
            for (j = 0; j < math_random_int_below(9); j++) {
                u8 swapped = buffer.seq.x[j + 1];
                buffer.seq.x[j + 1] = buffer.seq.x[j];
                buffer.seq.x[j] = swapped;
            }
        }
        for (k = 0; k < data->count; k++)
            data->order[k] = buffer.seq.x[k];
        angle = FastAddRotations(moby->angle, 1.5707964897155762f);
        moby->mode = 0xFF;
        moby->state = 1;
        moby->angle = angle;
        data->effect = -1;
        data->timer = ((s32)(FloatToInt(g_ribbon_duration * 60.0f)) * 5 + 2) / 6;
        moby->flags |= 0x41;
        break;
    }
    case 1: {
        float radius, half_height;
        float sphere[4];
        radius = data->radius * 0.5f;
        half_height = (float)data->count * data->step * 0.5f;
        *(Quad *)sphere = *(Quad *)obj->position;
        sphere[2] += half_height;
        sphere[3] = square_root(half_height * half_height + radius * radius);
        if (fast_vec_dist(obj->position, g_hero_l06_position) < 80.0f) {
            if ((float)fast_bsphere_check(sphere, 80.0f) >= 0.0f)
                gfx_add_draw_callback_third(gfx_draw_ripple_grid_pal, obj);
        }
        if (!snd_is_voice_playing_for_owner(obj, data->effect))
            data->effect = PlayMobySound(0, 4, obj);
        break;
    }
    case 2: {
        int i;
        float radius, half_height;
        fast_dec_word_timer(&data->timer);
        i = data->effect;
        if (i != -1) {
            Effect *voice = (Effect *)(g_sound_state + i * 0x70);
            if (voice->owner == obj && voice->active)
                snd_stop_voice(i);
        }
        data->effect = -1;
        radius = data->radius * 0.5f;
        half_height = (float)data->count * data->step * 0.5f;
        buffer.q = *(Quad *)obj->position;
        buffer.f[2] += half_height;
        buffer.f[3] = square_root(half_height * half_height + radius * radius);
        if (fast_vec_dist(obj->position, g_hero_l06_position) < 80.0f &&
            (float)fast_bsphere_check(&buffer, 80.0f) >= 0.0f)
            gfx_add_draw_callback_third(gfx_draw_ripple_grid_pal, obj);
        break;
    }
    }
}
