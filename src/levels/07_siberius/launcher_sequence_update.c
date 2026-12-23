#include "include_asm.h"
#include "names.h"

/* func_L07_003EE708 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it. */

typedef int TI128 __attribute__((mode(TI)));

extern void moby_mark_spawned(int);
extern float math_random_angle();
extern void moby_set_state(char *, int, int);
extern int IsPointInCuboid(char *, int);
extern void path_reset_follower_to_point(char *);
extern int flag_set_first_pending(char *);
extern float SteerTowardTarget(char *);
extern int moby_count_group_not_in_state(int, int);
extern int math_fast_float_d(void *);
extern int flag_is_third_pending_set(char *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern int PlayMobySound(int, int, char *);
extern void entity_launch_member_a(char *, void *, void *, char *, int);
extern void entity_launch_member_b(char *, void *, void *, char *, int);
extern float ApproachValue(void *, float, float);
extern void *part_find_owned_effect_slot(char *, int, int);
extern float moby_update_aim_target_strength(char *, int);
extern void part_spawn_masked_debris(char *, int, void *, int, float, float, float, float);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern char *part_spawn_blast_effect_moby(char *, void *, void *, float);

extern char g_hero_position[];
extern char g_hero_position_block[];
extern int g_launcher_launch_offset __attribute__((sda));
extern unsigned short *g_moby_l07_group_lists[];
extern char *g_moby_l07_array[] __attribute__((sda));
extern int g_entity_group_count[] __attribute__((sda));
extern void *D_L07_002A3380[];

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
    static void *cases[6] = {&&c0, &&c1, &&c4, &&c2, &&c3, &&c5};
    char *moby = moby_arg;
    L07State *pvars;
    unsigned int state;

    state = *(unsigned char *)(moby + 0x20);
    pvars = *(L07State **)(moby + 0x68);
    if (state < 6)
        goto *D_L07_002A3380[state];
    goto tail;
c0:
    if (pvars->h24 == 0) {
        pvars->h24 = 0x28;
        pvars->health = 40.0f;
    }
    pvars->f104 = math_random_angle();
    pvars->f108 = math_random_angle();
    *(TI128 *)pvars->home_position = *(TI128 *)(moby + 0x10);
    moby_set_state(moby, 1, -1);
    *(int *)(moby + 0x98) = 0;
    *(unsigned short *)(moby + 0x34) = (*(unsigned short *)(moby + 0x34) | 0x41) & 0xEFFF;
    goto tail;
c1:
    if (pvars->trigger_cuboid != -1) {
        if (IsPointInCuboid(g_hero_position, pvars->trigger_cuboid))
            path_reset_follower_to_point(moby);
    }
    goto tail;
c4: {
    int i;

    if (flag_set_first_pending(moby))
        pvars->next_group_timer = 0x3C;
    SteerTowardTarget(moby);
    i = pvars->group_index;
    if (i >= 6 || pvars->group_ids[i + 1] == -1) {
        moby_set_state(moby, 5, -1);
    } else {
        if (moby_count_group_not_in_state(pvars->group_ids[i], -1) == 0) {
            if (math_fast_float_d(&pvars->next_group_timer)) {
                pvars->group_index = pvars->group_index + 1;
                moby_set_state(moby, 3, -1);
            }
        }
    }
    goto tail;
}
c2:
    SteerTowardTarget(moby);
    if (flag_is_third_pending_set(moby))
        moby_set_state(moby, 3, -1);
    goto tail;
c3: {
    float distance;
    unsigned short *id_ptr;
    char *member;
    char launch_pos[16];

    distance = SteerTowardTarget(moby);
    if (distance < 3.0f) {
        if (pvars->group_ids[pvars->group_index] != -1) {
            matrix_mul_vec3(launch_pos, &g_launcher_launch_offset, moby + 0xC0);
            FastVecAdd(launch_pos, launch_pos, moby + 0x10);
            for (id_ptr = g_moby_l07_group_lists[pvars->group_ids[pvars->group_index]];
                 (pvars->group_ids[pvars->group_index] & 0xFF) != 0xFF &&
                 pvars->group_ids[pvars->group_index] <= g_entity_group_count[0] && id_ptr != 0 &&
                 ((short)id_ptr[-1] >= 0 || id_ptr == g_moby_l07_group_lists[pvars->group_ids[pvars->group_index]]);
                 id_ptr++) {
                member = g_moby_l07_array[0] + ((*id_ptr & 0x7FFF) << 8);
                if (member == 0)
                    break;
                if (*(unsigned char *)(member + 0x20) != 0xFE) {
                    if (*(unsigned char *)(member + 0x20) != 0xFD) {
                        switch (*(short *)(member + 0xAA)) {
                        case 0xD29 /* moby class 3369 */:
                            PlayMobySound(0, 0, moby);
                            entity_launch_member_a(member, launch_pos, member + 0x10, moby, pvars->f110);
                            break;
                        case 0xD2A /* moby class 3370 */:
                            PlayMobySound(0, 0, moby);
                            entity_launch_member_b(member, launch_pos, member + 0x10, moby, pvars->f110);
                            break;
                        }
                    }
                }
            }
        }
        moby_set_state(moby, 4, -1);
    }
    goto tail;
}
c5: {
    SteerTowardTarget(moby);
    ApproachValue(&pvars->exit_speed, 0.16666667f, 0.00083333335f);
    pvars->exit_progress += pvars->exit_speed;
    if (30.0f < pvars->exit_progress) {
        if (*(unsigned char *)(moby + 0x31) == 0) {
            moby_mark_spawned((int)moby);
            return;
        }
    }
}
tail:
    if (*(unsigned char *)(moby + 0x20) < 2)
        return;
    if (pvars->f110 != 0)
        return;
    {
        char blast_dir[16];
        int hit_slot;
        float damage;

        hit_slot = part_find_owned_effect_slot(moby, 0x10000, 0);
        damage = moby_update_aim_target_strength(moby, hit_slot);
        ApproachValue(&pvars->health, 0.0f, damage);
        *(unsigned char *)(moby + 0xA8) = 0xFF;
        if (pvars->health == 0.0f) {
            part_spawn_masked_debris(moby, 0x7F7, pvars->b60, 0xFF, 5.0f, 10.0f, 5.0f, 10.0f);
            FastVecSub(blast_dir, g_hero_position_block, moby + 0x10);
            vec_scale_to_length(blast_dir, blast_dir, 1.0f);
            part_spawn_blast_effect_moby(moby, moby + 0x10, blast_dir, 0.0f);
            PlayMobySound(2, 0, moby);
            moby_mark_spawned((int)moby);
        }
    }
}
