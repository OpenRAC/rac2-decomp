#include "names.h"
/* func_PAL_L26_003DFB1C, the PAL copy of func_L26_003DB818: the same C, where the compare 300
 * becomes 250, all three func_002A7820 results stored at +0x220 are scaled to 50 Hz, the last
 * argument of func_PAL_002A7E68 goes 20 > 17 and 10 > 8, and func_00282F20's factor goes
 * 0.083333336f > 0.10000001f. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct CreatureUpdateVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0xAC];
    /* 0xD0 */ f32 unk_D0[4];
    /* 0xE0 */ u8 pad_E0[0xEC];
    /* 0x1CC */ f32 unk_1CC;
    /* 0x1D0 */ u8 pad_1D0[0x20];
    /* 0x1F0 */ f32 plane_in[4];
    /* 0x200 */ u8 pad_200[0x20];
    /* 0x220 */ s16 unk_220;
    /* 0x222 */ u8 pad_222[0x2];
    /* 0x224 */ s16 unk_224;
    /* 0x226 */ s16 unk_226;
    /* 0x228 */ u8 pad_228[0x8];
    /* 0x230 */ f32 plane_out[4];
} CreatureUpdateVars;

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;
typedef struct { int action[4]; } ActionChoices;
extern int g_hero_tether_enabled;
extern ActionChoices g_creature_action_choices;
extern float g_creature_float_threshold __attribute__((sda));
extern int flying_creature_update_state_pal(unsigned char *);
extern void moby_set_state(unsigned char *, int, int);
extern unsigned long moby_dispatch_action_by_kind(void *, void *);
extern void group_destroy_attached_parts(char *, char *);
extern void SetDeathBits_pal(void *, int, int);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int PlayMobySound(int, int, char *);
extern void *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, int, int, int, void *, float, float);
extern void mat_get_euler_angles(float *, float *);
extern void vec_scale_to_length(void *, void *, float);
extern void part_spawn_masked_debris_pal(char *, int, float *, float, float, float, float, unsigned char);
extern void DeleteMoby(void *);
extern int math_random_int_range(int, int);
extern int flag_set_first_pending(unsigned char *);
extern int math_random_int_below(int);
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_check_target_point_from_offset(char *, void *);
extern void moby_aim_at_target_offset_pal(char *, char *);
extern float coll_sample_height_at_position(unsigned char *, void *, void *);
extern float math_fabs(float);
extern float moby_get_anim_value(char *);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern void creature_tick_timers_pal(void *);

void creature_update_pal(Moby *object) {
    /* Mutually exclusive uses of the same 16-byte retail workspace. */
    union { ActionChoices choices; Vector position; } workspace;
    Vector seed;
    Vector velocity;
    CreatureUpdateVars *private;
    unsigned long flags;
    float time;
    int next;
    int i;
    if (!g_hero_tether_enabled) return;
    private = object->pvars;
    if (flying_creature_update_state_pal(object)) { DeleteMoby(object); return; }
    switch (object->behavior) {
    case 0:
        if (private->unk_224 == 1) {
            if (object->state == 1) moby_set_state(object, 4, 2);
            else moby_set_state(object, 5, 2);
        } else if (private->unk_226) {
            moby_set_state(object, 3, 1);
            private->unk_226 = 0;
            if (private->unk_220 < 250)
                private->unk_220 = ((s32)(math_random_int_range(480, 600)) * 5 + 2) / 6;
        }
        break;
    case 1:
        if (private->unk_224 == 1)
            moby_set_state(object, 5, 2);
        else if (private->unk_220 == 0 && (object->anim_flags & MOBY_ANIM_ENDED))
            moby_set_state(object, 2, 0);
        break;
    case 2:
        if (private->unk_224 != 1 && object->state != 6) {
            moby_set_state(object, 3, 1);
            private->unk_220 = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
        }
        break;
    case 3:
        flags = moby_dispatch_action_by_kind(object, (char *)private + 0x50);
        if (((flags & 1UL) == 1UL) || private->unk_20 <= 0.0f) {
            group_destroy_attached_parts((char *)object, (char *)private + 0x270);
            SetDeathBits_pal(object, 0, 3);
            seed.q = 0;
            seed.f[2] = 1.0f;
            matrix_mul_vec3(&workspace.position, &seed, object->rot_rows);
            FastVecAdd(&workspace.position, &workspace.position, object->position);
            PlayMobySound(13, 0, (char *)object);
            SpawnExplosion_pal(&workspace.position, 0, 25, 20, 20, 20, 45, 0, 0, 1, 0, 0, 0.8f, 20.0f);
            mat_get_euler_angles(object->rot_rows, object->rot);
            vec_scale_to_length(&velocity, private->unk_D0, 0.10000001f);
            part_spawn_masked_debris_pal((char *)object, 0x3F8, velocity.f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
            DeleteMoby(object);
            return;
        }
        if (((flags & 2UL) == 2UL) || (unsigned char)((char *)private)[0x6A] > 1) {
            moby_set_state(object, 6, 2);
            private->unk_220 = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
        }
        break;
    }
    switch (object->state) {
    case 2:
        if (flag_set_first_pending(object) && object->next_seq != 2)
            anim_start_blended_pal(object, 2, 0, 17);
        break;
    case 3:
        workspace.choices = g_creature_action_choices;
        if (flag_set_first_pending(object) && object->next_seq != workspace.choices.action[math_random_int_below(4)])
            anim_start_blended_pal(object, workspace.choices.action[math_random_int_below(4)], 0, 17);
        moby_check_target_point_from_offset((char *)object, (&g_hero.motion));
        if (object->anim_flags & MOBY_ANIM_ENDED) {
            next = workspace.choices.action[math_random_int_below(4)];
            if (next == object->next_seq) next = (next + math_random_int_below(3)) % 4;
            if (object->next_seq != next) anim_start_blended_pal(object, next, 0, 17);
        }
        break;
    case 4:
        if (flag_set_first_pending(object) && object->next_seq != 4)
            anim_start_blended_pal(object, 4, 0, 8);
        if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state(object, 5, -1);
        break;
    case 5:
        if (flag_set_first_pending(object) && object->next_seq != 8)
            anim_start_blended_pal(object, 8, 0, 17);
        moby_aim_at_target_offset_pal((char *)object, private->plane_in);
        if ((private->unk_1CC < g_creature_float_threshold) &&
            (math_fabs(coll_sample_height_at_position(object, private->plane_in, private->plane_out)) < 0.17453295f))
            moby_set_state(object, 6, -1);
        break;
    case 6:
        if (flag_set_first_pending(object) && object->next_seq != 9)
            anim_start_blended_pal(object, 9, 8, 17);
        if (object->anim_flags & MOBY_ANIM_ENDED) moby_set_state(object, 5, -1);
        time = moby_get_anim_value((char *)object);
        if (object->seq == object->next_seq && time >= 18.0f && time <= 24.0f) {
            for (i = 0; i < 2; i++)
                coll_sweep_from_object(object, *(char **)((char *)private + 0x270 + i * 4) + 0x10,
                              0x4000001, 0, 1, 0, 0.333f, (float)(unsigned char)((char *)private)[0x34], 1.0f);
        }
        break;
    }
    creature_tick_timers_pal(object);
    return;
}
