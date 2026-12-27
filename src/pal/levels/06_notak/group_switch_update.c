#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/collision.h"

#include "moby_classes.h"
#include "pvars/group_switch.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "structs/vector.h"
extern void part_explode_object_into_pieces_pal(void *, void *, void *, void *, int, int, int, int,
                               int, int, int);
extern void initialize_path_moby_group_pal(int);
extern void update_path_moby_spacing_pal(char *);
extern char *SpawnExplosion_pal(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void part_spawn_spark_burst_l01_pal(float *, float *, int, int, int, float, float, float);
extern int g_moby_group_count_l06 __attribute__((sda));
extern char *D_L06_001B281C_abs[3] __attribute__((sda));
extern unsigned short *g_moby_group_lists_l06[];
extern CameraSystem g_camera_l06;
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
void group_switch_update_pal(char *moby_in)
{
    char *s1 = moby_in;
    GroupSwitchVars *vars;
    unsigned short *member_id;
    Moby *member;
    VoicePoolRow *sound_slot;
    char *member2;
    unsigned short *member_id2;
    int variant;
    unsigned int state;
    float spray_velocity[4];
    float spray_position[4];

    state = ((Moby *)s1)->state;
    vars = ((Moby *)s1)->pvars;
    switch (state) {
    case 0:
        ((Moby *)s1)->update_dist = 0xFE;
        initialize_path_moby_group_pal(((Moby *)s1)->group);
        break;
    case 1:
        if (vars->stop_region != -1 && coll_point_inside_region((char *)g_camera_l06.pos, vars->stop_region) != 0) {
            FOR_EACH_ID(member_id) {
                member = D_L06_001B281C_abs[0] + ((*member_id & 0x7FFF) << 8);
                if (member == 0)
                    break;
                member->in_view = 0;
                member->flags |= 1;
            }
            moby_set_state(s1, 4, -1);
        }
        update_path_moby_spacing_pal(s1);
        sound_slot = VOICE_ROW(vars->sound);
        if ((int)sound_slot->voice.moby != (int)s1 || sound_slot->voice.state == VOICE_FREE)
            vars->sound = PlayMobySound(0, 4, s1);
        if (((Moby *)s1)->in_view == 0)
            break;
        if (fast_dec_word_timer(&vars->delay)) {
            if (((Moby *)s1)->flags & 0x10) {
                ((Moby *)s1)->flags &= 0xFFEF;
                vars->delay = vars->delay_length;
            } else {
                ((Moby *)s1)->flags |= 0x10;
                vars->delay = 4;
            }
        }
        if (moby_get_hit(s1, 0x4010000, 0)) {
            variant = ((Moby *)s1)->oclass == MOBY_CLASS_GROUP_SWITCH ? 2 : 3;
            part_explode_object_into_pieces_pal(s1, &g_switch_explode_param_a, &g_switch_explode_param_b, &g_switch_explode_param_c, 0xFFFF, 1, variant, 0, 0xFFFF,
                              0xFF, 0);
            ((Moby *)s1)->parts_left = (1 << variant) - 0x8000;
            SpawnExplosion_pal(((Moby *)s1)->position, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 1, 1.0f, 20.0f, 1, 0, 0, 0);
            moby_set_state(s1, 2, -1);
            vars->next_speed = 0;
            vars->speed = 0;
            vars->restart_delay = 0x96;
            ((Moby *)s1)->collision = 0;
        }
        ((Moby *)s1)->hit_slot = 0xFF;
        ((Moby *)s1)->rot[2] = FastAddRotations(((Moby *)s1)->rot[2], DEG(180));
        euler_rotation_basis(((Moby *)s1)->rot_rows, ((Moby *)s1)->rot);
        break;
    case 4:
        if (coll_point_inside_region((char *)g_camera_l06.pos, vars->stop_region) == 0) {
            FOR_EACH_ID(member_id2) {
                member2 = D_L06_001B281C_abs[0] + ((*member_id2 & 0x7FFF) << 8);
                if (member2 == 0)
                    break;
                *(unsigned char *)(member2 + 0x31) = 1;
                *(unsigned short *)(member2 + 0x34) &= 0xFFFE;
            }
            moby_set_state(s1, 1, -1);
        }
        break;
    case 2:
        ((Moby *)s1)->rot[1] = (((Moby *)s1)->rot[1] - (PI / 4)) * 0.94f + (PI / 4);
        euler_rotation_basis(((Moby *)s1)->rot_rows, ((Moby *)s1)->rot);
        ((Moby *)s1)->position[2] = ((Moby *)s1)->position[2] - PAL_SPEED(PER_SEC(1.2f));
        if (math_random_int_below(4) == 0 && ((Moby *)s1)->oclass == MOBY_CLASS_GROUP_SWITCH) {
            *(VecQuad *)spray_velocity = 0;
            spray_velocity[2] = PAL_SPEED(PER_SEC(5));
            moby_compute_local_point(s1, spray_position, -1.5f, 0.0f, 1.0f);
            part_spawn_spark_burst_l01_pal(spray_position, spray_velocity, 1, 0x40F0E0D0, 0, PAL_SPEED(PER_SEC(2.5f)), 2.0f, 1.02f);
        }
        if (fast_dec_word_timer(&vars->restart_delay)) {
            ((Moby *)s1)->in_view = 0;
            ((Moby *)s1)->flags |= 1;
            moby_set_state(s1, 3, -1);
        }
    case 3:
            break;
    }
    return;
}
