#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/vector.h"
extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, int, int);
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, int, int, int, int,
                               int, int, int);
extern void moby_compute_local_point(char *, float *, float, float, float);
extern float FastAddRotations(float, float);
extern int PlayMobySound(int, int, char *);
extern SoundVoices g_sound_state;
extern void *D_L06_002E1DA0[];
extern void initialize_path_moby_group_pal(int);
extern void update_path_moby_spacing_pal(char *);
extern int coll_point_inside_region(void *, int);
extern int fast_dec_word_timer(void *);
extern int math_random_int_below(int);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void euler_rotation_basis(void *, void *);
extern void part_l01_spawn_spark_burst_pal(float *, float *, int, int, int, float, float, float);
extern int g_moby_l06_group_count __attribute__((sda));
extern char *D_L06_001B281C_abs[3] __attribute__((sda));
extern unsigned short *g_group_l06_id_lists[];
extern char g_hero_l06_position[];
extern int g_switch_explode_param_a __attribute__((sda));
extern int g_switch_explode_param_b __attribute__((sda));
extern int g_switch_explode_param_c __attribute__((sda));
#define GROUP (*(unsigned char *)(s1 + 0x21))
#define FOR_EACH_ID(id_ptr) \
    for (id_ptr = D_L06_001FB3A0[GROUP]; \
         GROUP != 0xFF && GROUP <= D_L06_001B2838 && id_ptr != 0 && \
         ((id_ptr != 0 && (short)id_ptr[-1] >= 0) || id_ptr == D_L06_001FB3A0[GROUP]); \
         id_ptr++)

/* Updates a switch-like object (moby classes 2155 and 2157) that controls a group of other mobys, turning them on and off (PAL: 50 Hz timings). */
void group_switch_update_pal(char *moby)
{
    static void *cases[5] = {&&c0, &&c1, &&c2, &&done, &&c4};
    char *s1 = moby;
    char *state;
    unsigned short *id_ptr;
    char *member;
    VoicePoolRow *sound_slot;
    char *member_b;
    unsigned short *id_ptr_b;
    int cls;
    unsigned int state_index;
    float velocity[4];
    float point[4];

    state_index = ((Moby *)s1)->state;
    state = ((Moby *)s1)->pvars;
    if (state_index < 5)
        goto *D_L06_002E1DA0[state_index];
    goto done;
c0:
    ((Moby *)s1)->update_dist = 0xFE;
    initialize_path_moby_group_pal(((Moby *)s1)->group);
    goto done;
c1:
    if (*(int *)(state + 0x64) != -1 && coll_point_inside_region(g_hero_l06_position, *(int *)(state + 0x64)) != 0) {
        FOR_EACH_ID(id_ptr) {
            member = D_L06_001B281C_abs[0] + ((*id_ptr & 0x7FFF) << 8);
            if (member == 0)
                break;
            *(unsigned char *)(member + 0x31) = 0;
            *(unsigned short *)(member + 0x34) |= 1;
        }
        moby_set_state(s1, 4, -1);
    }
    update_path_moby_spacing_pal(s1);
    sound_slot = VOICE_ROW(*(int *)(state + 0x54));
    if ((int)sound_slot->voice.moby != (int)s1 || sound_slot->voice.state == VOICE_FREE)
        *(int *)(state + 0x54) = PlayMobySound(0, 4, s1);
    if (((Moby *)s1)->in_view == 0)
        goto done;
    if (fast_dec_word_timer(state + 0x44)) {
        if (((Moby *)s1)->flags & 0x10) {
            ((Moby *)s1)->flags &= 0xFFEF;
            *(int *)(state + 0x44) = *(int *)(state + 0x48);
        } else {
            ((Moby *)s1)->flags |= 0x10;
            *(int *)(state + 0x44) = 4;
        }
    }
    if (moby_get_hit(s1, 0x4010000, 0)) {
        cls = ((Moby *)s1)->oclass == 0x86B ? 2 : 3;
        part_explode_object_into_pieces_pal(s1, &g_switch_explode_param_a, &g_switch_explode_param_b, &g_switch_explode_param_c, 0xFFFF, 1, cls, 0, 0xFFFF,
                          0xFF, 0);
        ((Moby *)s1)->parts_left = (1 << cls) - 0x8000;
        SpawnExplosion_pal(((Moby *)s1)->position, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 1, 1.0f, 20.0f, 1, 0, 0, 0);
        moby_set_state(s1, 2, -1);
        *(int *)(state + 0x38) = 0;
        *(int *)(state + 0x14) = 0;
        *(int *)(state + 0x58) = 0x96;
        ((Moby *)s1)->collision = 0;
    }
    ((Moby *)s1)->hit_slot = 0xFF;
    ((Moby *)s1)->rot[2] = FastAddRotations(((Moby *)s1)->rot[2], 3.141593f);
    euler_rotation_basis(((Moby *)s1)->rot_rows, ((Moby *)s1)->rot);
    goto done;
c4:
    if (coll_point_inside_region(g_hero_l06_position, *(int *)(state + 0x64)) == 0) {
        FOR_EACH_ID(id_ptr_b) {
            member_b = D_L06_001B281C_abs[0] + ((*id_ptr_b & 0x7FFF) << 8);
            if (member_b == 0)
                break;
            *(unsigned char *)(member_b + 0x31) = 1;
            *(unsigned short *)(member_b + 0x34) &= 0xFFFE;
        }
        moby_set_state(s1, 1, -1);
    }
    goto done;
c2:
    ((Moby *)s1)->rot[1] = (((Moby *)s1)->rot[1] - 0.7853982f) * 0.94f + 0.7853982f;
    euler_rotation_basis(((Moby *)s1)->rot_rows, ((Moby *)s1)->rot);
    ((Moby *)s1)->position[2] = ((Moby *)s1)->position[2] - 0.024000002f;
    if (math_random_int_below(4) == 0 && ((Moby *)s1)->oclass == 0x86B) {
        *(VecQuad *)velocity = 0;
        velocity[2] = 0.10000001f;
        moby_compute_local_point(s1, point, -1.5f, 0.0f, 1.0f);
        part_l01_spawn_spark_burst_pal(point, velocity, 1, 0x40F0E0D0, 0, 0.050000004f, 2.0f, 1.02f);
    }
    if (fast_dec_word_timer(state + 0x58)) {
        ((Moby *)s1)->in_view = 0;
        ((Moby *)s1)->flags |= 1;
        moby_set_state(s1, 3, -1);
    }
done:
    return;
}
