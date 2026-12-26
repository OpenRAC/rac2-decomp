#include "names.h"
/* func_PAL_L26_003DFB1C, the PAL copy of func_L26_003DB818: the same C, where the compare 300
 * becomes 250, all three func_002A7820 results stored at +0x220 are scaled to 50 Hz, the last
 * argument of func_PAL_002A7E68 goes 20 > 17 and 10 > 8, and func_00282F20's factor goes
 * 0.083333336f > 0.10000001f. */
#include "common.h"
#include "structs/moby.h"

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;
typedef struct { int action[4]; } ActionChoices;
extern int g_hero_tether_enabled;
extern ActionChoices g_creature_action_choices;
extern float g_creature_float_threshold __attribute__((sda));
extern float g_hero_position[4];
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
    char *private;
    unsigned long flags;
    float time;
    int next;
    int i;
    if (!g_hero_tether_enabled) return;
    private = object->pvars;
    if (flying_creature_update_state_pal(object)) { DeleteMoby(object); return; }
    switch (object->behavior) {
    case 0:
        if (*(short *)(private + 0x224) == 1) {
            if (object->state == 1) moby_set_state(object, 4, 2);
            else moby_set_state(object, 5, 2);
        } else if (*(short *)(private + 0x226)) {
            moby_set_state(object, 3, 1);
            *(short *)(private + 0x226) = 0;
            if (*(short *)(private + 0x220) < 250)
                *(short *)(private + 0x220) = ((s32)(math_random_int_range(480, 600)) * 5 + 2) / 6;
        }
        break;
    case 1:
        if (*(short *)(private + 0x224) == 1)
            moby_set_state(object, 5, 2);
        else if (*(short *)(private + 0x220) == 0 && (object->anim_flags & 2))
            moby_set_state(object, 2, 0);
        break;
    case 2:
        if (*(short *)(private + 0x224) != 1 && object->state != 6) {
            moby_set_state(object, 3, 1);
            *(short *)(private + 0x220) = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
        }
        break;
    case 3:
        flags = moby_dispatch_action_by_kind(object, private + 0x50);
        if (((flags & 1UL) == 1UL) || *(float *)(private + 0x20) <= 0.0f) {
            group_destroy_attached_parts((char *)object, private + 0x270);
            SetDeathBits_pal(object, 0, 3);
            seed.q = 0;
            seed.f[2] = 1.0f;
            matrix_mul_vec3(&workspace.position, &seed, object->rot_rows);
            FastVecAdd(&workspace.position, &workspace.position, object->position);
            PlayMobySound(13, 0, (char *)object);
            SpawnExplosion_pal(&workspace.position, 0, 25, 20, 20, 20, 45, 0, 0, 1, 0, 0, 0.8f, 20.0f);
            mat_get_euler_angles(object->rot_rows, object->rot);
            vec_scale_to_length(&velocity, private + 0xD0, 0.10000001f);
            part_spawn_masked_debris_pal((char *)object, 0x3F8, velocity.f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF);
            DeleteMoby(object);
            return;
        }
        if (((flags & 2UL) == 2UL) || (unsigned char)private[0x6A] > 1) {
            moby_set_state(object, 6, 2);
            *(short *)(private + 0x220) = ((s32)(math_random_int_range(580, 600)) * 5 + 2) / 6;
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
        moby_check_target_point_from_offset((char *)object, g_hero_position);
        if (object->anim_flags & 2) {
            next = workspace.choices.action[math_random_int_below(4)];
            if (next == object->next_seq) next = (next + math_random_int_below(3)) % 4;
            if (object->next_seq != next) anim_start_blended_pal(object, next, 0, 17);
        }
        break;
    case 4:
        if (flag_set_first_pending(object) && object->next_seq != 4)
            anim_start_blended_pal(object, 4, 0, 8);
        if (object->anim_flags & 2) moby_set_state(object, 5, -1);
        break;
    case 5:
        if (flag_set_first_pending(object) && object->next_seq != 8)
            anim_start_blended_pal(object, 8, 0, 17);
        moby_aim_at_target_offset_pal((char *)object, private + 0x1F0);
        if ((*(float *)(private + 0x1CC) < g_creature_float_threshold) &&
            (math_fabs(coll_sample_height_at_position(object, private + 0x1F0, private + 0x230)) < 0.17453295f))
            moby_set_state(object, 6, -1);
        break;
    case 6:
        if (flag_set_first_pending(object) && object->next_seq != 9)
            anim_start_blended_pal(object, 9, 8, 17);
        if (object->anim_flags & 2) moby_set_state(object, 5, -1);
        time = moby_get_anim_value((char *)object);
        if (object->seq == object->next_seq && time >= 18.0f && time <= 24.0f) {
            for (i = 0; i < 2; i++)
                coll_sweep_from_object(object, *(char **)(private + 0x270 + i * 4) + 0x10,
                              0x4000001, 0, 1, 0, 0.333f, (float)(unsigned char)private[0x34], 1.0f);
        }
        break;
    }
    creature_tick_timers_pal(object);
    return;
}
