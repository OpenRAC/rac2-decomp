#include "common.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "structs/hero.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/particles.h"

/* launcher_sequence_update is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */


extern void path_reset_follower_to_point(char *);
extern float SteerTowardTarget(char *);
extern void entity_launch_member_a(char *, void *, void *, char *, int);
extern void entity_launch_member_b(char *, void *, void *, char *, int);
extern void part_spawn_masked_debris(char *, int, void *, float, float, float, float, int);

extern CameraSystem g_camera_l07;
extern int g_launcher_launch_offset __attribute__((sda));
extern unsigned short *g_moby_group_lists_l07[];
extern Moby *g_moby_pool_start_l07[] __attribute__((sda));
extern int g_moby_group_count_l07[] __attribute__((sda));

typedef struct {
    char pad00[0x20];
    float health;
    short h24;
    char pad26[0x60 - 0x26];
    char b60[0x30];
    int trigger_cuboid;
    char pad94[0x9C - 0x94];
    int group_ids[7];
    char padB8[0xF0 - 0xB8];
    char home_position[0x10];
    char pad100[0x104 - 0x100];
    float f104;
    float f108;
    char pad10C[0x110 - 0x10C];
    int f110;
    float exit_speed;
    float exit_progress;
    char pad11C[0x120 - 0x11C];
    int group_index;
    int next_group_timer;
} L07State;

/* Per-frame update for moby class 3396. It works through a list of moby groups, launching the
   class 3369 and 3370 members of each in turn, and once the list is done waits and marks itself
   spawned; after its health (starting at 40) runs out it bursts into debris and explodes. */
void launcher_sequence_update(char *moby_arg)
{
    Moby *moby = moby_arg;
    L07State *pvars;
    unsigned int state;

    state = moby->state;
    pvars = moby->pvars;
    switch (state) {
    case 0:
            if (pvars->h24 == 0) {
                pvars->h24 = 0x28;
                pvars->health = 40.0f;
            }
            pvars->f104 = math_random_angle();
            pvars->f108 = math_random_angle();
            vec_copy(pvars->home_position, moby->position);
            moby_set_state(moby, 1, -1);
            moby->collision = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            break;
    case 1:
            if (pvars->trigger_cuboid != -1) {
                if (IsPointInCuboid((char *)g_hero.motion.pos, pvars->trigger_cuboid))
                    path_reset_follower_to_point(moby);
            }
            break;
    case 4: {
            int i;

            if (flag_set_first_pending(moby))
                pvars->next_group_timer = 0x3C;
            SteerTowardTarget(moby);
            i = pvars->group_index;
            if (i >= 6 || pvars->group_ids[i + 1] == -1) {
                moby_set_state(moby, 5, -1);
            } else {
                if (moby_count_group_not_in_state(pvars->group_ids[i], -1) == 0) {
                    if (fast_dec_word_timer(&pvars->next_group_timer)) {
                        pvars->group_index = pvars->group_index + 1;
                        moby_set_state(moby, 3, -1);
                    }
                }
            }
            break;
        }
    case 2:
            SteerTowardTarget(moby);
            if (flag_is_third_pending_set(moby))
                moby_set_state(moby, 3, -1);
            break;
    case 3: {
            float distance;
            unsigned short *id_ptr;
            Moby *member;
            char launch_pos[16];

            distance = SteerTowardTarget(moby);
            if (distance < 3.0f) {
                if (pvars->group_ids[pvars->group_index] != -1) {
                    matrix_mul_vec3(launch_pos, &g_launcher_launch_offset, moby->rot_rows);
                    FastVecAdd(launch_pos, launch_pos, moby->position);
                    for (id_ptr = g_moby_group_lists_l07[pvars->group_ids[pvars->group_index]];
                         (pvars->group_ids[pvars->group_index] & 0xFF) != 0xFF &&
                         pvars->group_ids[pvars->group_index] <= g_moby_group_count_l07[0] && id_ptr != 0 &&
                         ((short)id_ptr[-1] >= 0 || id_ptr == g_moby_group_lists_l07[pvars->group_ids[pvars->group_index]]);
                         id_ptr++) {
                        member = &g_moby_pool_start_l07[0][*id_ptr & 0x7FFF];
                        if (member == 0)
                            break;
                        if (member->state != MOBY_FREE) {
                            if (member->state != MOBY_DELETED) {
                                switch (member->oclass) {
                                case MOBY_CLASS_SIBERIUS_ENTITY_ACTIONS:
                                    PlayMobySound(0, 0, moby);
                                    entity_launch_member_a(member, launch_pos, member->position, moby, pvars->f110);
                                    break;
                                case MOBY_CLASS_SHOOTER_ENTITY:
                                    PlayMobySound(0, 0, moby);
                                    entity_launch_member_b(member, launch_pos, member->position, moby, pvars->f110);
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
            SteerTowardTarget(moby);
            ApproachValue(&pvars->exit_speed, PER_SEC(10), PER_SEC_SQ(3));
            pvars->exit_progress += pvars->exit_speed;
            if (30.0f < pvars->exit_progress) {
                if (moby->in_view == 0) {
                    DeleteMoby((int)moby);
                    return;
                }
            }
        }
    }
    if (moby->state < 2)
        return;
    if (pvars->f110 != 0)
        return;
    {
        char blast_dir[16];
        Impact *hit_slot;
        float damage;

        hit_slot = moby_get_hit(moby, 0x10000, 0);
        damage = moby_update_aim_target_strength(moby, (int)hit_slot);
        ApproachValue(&pvars->health, 0.0f, damage);
        moby->hit_slot = 0xFF;
        if (pvars->health == 0.0f) {
            part_spawn_masked_debris(moby, 0x7F7, pvars->b60, 5.0f, 10.0f, 5.0f, 10.0f, 0xFF);
            FastVecSub(blast_dir, g_camera_l07.pos, moby->position);
            vec_scale_to_length(blast_dir, blast_dir, 1.0f);
            part_spawn_blast_effect_moby(moby, moby->position, blast_dir, 0.0f);
            PlayMobySound(2, 0, moby);
            DeleteMoby((int)moby);
        }
    }
}
