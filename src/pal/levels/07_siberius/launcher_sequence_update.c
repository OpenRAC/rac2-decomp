#include "common.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"

extern void path_reset_follower_to_point(char *);
extern float SteerTowardTarget_pal(char *);
extern void entity_launch_member_a_pal(char *, void *, void *, char *, int);
extern void entity_launch_member_b_pal(char *, void *, void *, char *, int);
extern float moby_update_aim_target_strength_pal(char *, int);
extern void part_spawn_masked_debris_pal(char *, int, void *, int, float, float, float, float);
extern char *part_spawn_blast_effect_moby_pal(char *, void *, void *, float);
extern CameraSystem g_camera_l07;
extern int g_launcher_launch_offset __attribute__((sda));
extern unsigned short *g_moby_group_lists_l07[];
extern Moby *g_moby_pool_start_l07[] __attribute__((sda));
extern int g_moby_group_count_l07[] __attribute__((sda));
typedef struct {
    char pad00[0x20];
    float f20;
    short h24;
    char pad26[0x60 - 0x26];
    char b60[0x30];
    int f90;
    char pad94[0x9C - 0x94];
    int ids[7];
    char padB8[0xF0 - 0xB8];
    char b0F0[0x10];
    char pad100[0x104 - 0x100];
    float f104;
    float f108;
    char pad10C[0x110 - 0x10C];
    int f110;
    float f114;
    float f118;
    char pad11C[0x120 - 0x11C];
    int idx;
    int f124;
} L07State;

/* The object's six states, state 0 to 5 (anything above only runs the tail). */
void launcher_sequence_update_pal(char *moby_arg)
{
    Moby *moby = moby_arg;
    L07State *state;
    unsigned int state_id;

    state_id = moby->state;
    state = moby->pvars;
    switch (state_id) {
    case 0:
            if (state->h24 == 0) {
                state->h24 = 0x28;
                state->f20 = 40.0f;
            }
            state->f104 = math_random_angle();
            state->f108 = math_random_angle();
            vec_copy(state->b0F0, moby->position);
            moby_set_state(moby, 1, -1);
            moby->collision = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            break;
    case 1:
            if (state->f90 != -1) {
                if (IsPointInCuboid((char *)g_hero.motion.pos, state->f90))
                    path_reset_follower_to_point(moby);
            }
            break;
    case 4: {
            int i;

            if (flag_set_first_pending(moby))
                state->f124 = 0x32;
            SteerTowardTarget_pal(moby);
            i = state->idx;
            if (i >= 6 || state->ids[i + 1] == -1) {
                moby_set_state(moby, 5, -1);
            } else {
                if (moby_count_group_not_in_state(state->ids[i], -1) == 0) {
                    if (fast_dec_word_timer(&state->f124)) {
                        state->idx = state->idx + 1;
                        moby_set_state(moby, 3, -1);
                    }
                }
            }
            break;
        }
    case 2:
            SteerTowardTarget_pal(moby);
            if (flag_is_third_pending_set(moby))
                moby_set_state(moby, 3, -1);
            break;
    case 3: {
            float distance;
            unsigned short *id_ptr;
            Moby *member;
            char launch_pos[16];

            distance = SteerTowardTarget_pal(moby);
            if (distance < 3.0f) {
                if (state->ids[state->idx] != -1) {
                    matrix_mul_vec3(launch_pos, &g_launcher_launch_offset, moby->rot_rows);
                    FastVecAdd(launch_pos, launch_pos, moby->position);
                    for (id_ptr = g_moby_group_lists_l07[state->ids[state->idx]];
                         (state->ids[state->idx] & 0xFF) != 0xFF &&
                         state->ids[state->idx] <= g_moby_group_count_l07[0] && id_ptr != 0 &&
                         ((short)id_ptr[-1] >= 0 || id_ptr == g_moby_group_lists_l07[state->ids[state->idx]]);
                         id_ptr++) {
                        member = &g_moby_pool_start_l07[0][*id_ptr & 0x7FFF];
                        if (member == 0)
                            break;
                        if (member->state != MOBY_FREE) {
                            if (member->state != MOBY_DELETED) {
                                switch (member->oclass) {
                                case MOBY_CLASS_SIBERIUS_ENTITY_ACTIONS:
                                    PlayMobySound(0, 0, moby);
                                    entity_launch_member_a_pal(member, launch_pos, member->position, moby, state->f110);
                                    break;
                                case MOBY_CLASS_SHOOTER_ENTITY:
                                    PlayMobySound(0, 0, moby);
                                    entity_launch_member_b_pal(member, launch_pos, member->position, moby, state->f110);
                                    break;
                                }
                            }
                        }
                    }
                }
                moby_set_state(moby, 4, -1);
            }
            break;
        }
    case 5: {
            SteerTowardTarget_pal(moby);
            ApproachValue(&state->f114, PAL_SPEED(PER_SEC(10)), 0.0012f);
            state->f118 += state->f114;
            if (30.0f < state->f118) {
                if (moby->in_view == 0) {
                    DeleteMoby((int)moby);
                    return;
                }
            }
        }
    }
    if (moby->state < 2)
        return;
    if (state->f110 != 0)
        return;
    {
        char blast_dir[16];
        Impact *slot_id;
        float damage;

        slot_id = moby_get_hit(moby, 0x10000, 0);
        damage = moby_update_aim_target_strength_pal(moby, (int)slot_id);
        ApproachValue(&state->f20, 0.0f, damage);
        moby->hit_slot = 0xFF;
        if (state->f20 == 0.0f) {
            part_spawn_masked_debris_pal(moby, 0x7F7, state->b60, 0xFF, 5.0f, 10.0f, 5.0f, 10.0f);
            FastVecSub(blast_dir, g_camera_l07.pos, moby->position);
            vec_scale_to_length(blast_dir, blast_dir, 1.0f);
            part_spawn_blast_effect_moby_pal(moby, moby->position, blast_dir, 0.0f);
            PlayMobySound(2, 0, moby);
            DeleteMoby((int)moby);
        }
    }
}
