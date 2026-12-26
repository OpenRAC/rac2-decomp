#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DroneKillWithEffectsVars {
    /* 0x00 */ u8 pad_00[0x221];
    /* 0x221 */ u8 unk_221;
    /* 0x222 */ u8 pad_222[0x3F];
    /* 0x261 */ u8 unk_261;
} DroneKillWithEffectsVars;

extern int PlayMobySound(int, int, char *);
extern float math_random_float_range(float, float);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void func_PAL_002A0F68(char *);
extern char *SpawnExplosion_pal(char *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern int snd_play_from_class_bank(int, int, void *, int);
extern void anim_start_blended_pal(void *, int, int, int);
extern void func_PAL_002A0F68(char *);
extern void moby_set_state(void *, int, int);
extern void vec_random_direction(float *, float, float);
extern void drone_kill_with_effects(char *);
extern void vec_random_direction(float *out, float a, float b);
extern float math_random_float_range(float a, float b);
extern void part_spawn_masked_debris_pal(char *self, int mask, float *arg2, unsigned char arg3,
                           float f0, float f1, float f2, float f3);
extern int PlayMobySound(int index, int a1, char *a2);
extern void moby_detach_manipulator(char *list, char *node);

/* Spawns the object's jitter effect while its flag byte is set, then retires the state. */
void drone_kill_with_effects_pal(Moby *obj)
{
    DroneKillWithEffectsVars *state;
    unsigned short flags;
    float v[3];

    if (obj->state == 0)
        return;

    if (obj->in_view != 0) {
        float jitter_min = 0.20000002f;

        vec_random_direction(v, jitter_min, 0.40000004f);
        v[2] = math_random_float_range(0.10000001f, jitter_min);
        part_spawn_masked_debris_pal(obj, 3, v, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(1, 0, obj);
        SpawnExplosion_pal(obj->position, 1, 0x19, 0xA, 0xA, 5, 0, 1, 1.0f, 20.0f, 0, 0, 0, 0);
        snd_play_from_class_bank(0, 0, obj, 0xDF7);
    }

    moby_set_state(obj, 1, 0);
    anim_start_blended_pal(obj, 0, 0, 3);
    func_PAL_002A0F68(obj);

    state = obj->pvars;
    flags = obj->flags;
    obj->in_view = 0;
    obj->collision = 0;
    obj->flags = (flags & 0xEFFF) | 0x47;

    if (state->unk_221)
        moby_detach_manipulator(obj, (char *)state + 0x220);
    if (state->unk_261)
        moby_detach_manipulator(obj, (char *)state + 0x260);
}

