#include "names.h"
/* Test the camera trigger volumes, marking the descriptor done when none apply. */
#include "common.h"
extern char *g_camera_def_table __attribute__((section(".sdata")));
extern char *g_follow_camera_object;
extern char g_hero_position[];
extern float math_fabs(float);
extern float vec_distance_xy(char *, char *);
extern int IsPointInCuboid(char *, int);
extern int coll_point_inside_record_volume(char *, int);
extern int coll_is_point_inside_unit_sphere(char *, int);
typedef struct { char pad[0x30]; char pos[16]; char rest[0x40]; } Entry_b0898;
extern Entry_b0898 *g_aranos_launch_poses __attribute__((section(".sdata")));
typedef struct {
 char pad[0x80]; char position[16]; char pad90[0x174-0x90]; float speed; char pad178[0x2294-0x178]; int mode;
 char pad2298[0x22B4-0x2298]; unsigned char flag;
} Global_b0898;
extern Global_b0898 D_00189E20_b0898;
/* Tests whether the camera's trigger still applies: returns 1 when the hero's mode, movement and
   speed allow it and the hero is inside one of its cuboid, record or sphere volumes. When no
   volume matches, it sets the entry's done flag and returns 0; a failed hero condition returns 0
   without setting it. */
int cam_test_trigger_volumes(char *camera)
{
    char *follow_camera = g_follow_camera_object;
    char *follow_vars = *(char **)(follow_camera + 0x70);
    char *move = follow_vars + 0x160;
    char *rot = follow_vars + 0x1C0;
    char *settings = *(char **)(g_camera_def_table + *(short *)(camera + 0x84) * 32 + 28);
    unsigned int in_hero_mode_1_or_2;
    if (*(short *)(follow_camera + 0x86) != 0) return 0;
    in_hero_mode_1_or_2 = D_00189E20_b0898.flag - 1U < 2U;
    if (*(short *)(settings + 0x4A) && !in_hero_mode_1_or_2) return 0;
    if (*(short *)(settings + 0x48) && in_hero_mode_1_or_2) return 0;
    if (*(int *)(settings + 0x34)) {
        if (math_fabs(*(float *)(move + 0x34)) > 0.01f) return 0;
        if (math_fabs(*(float *)(rot + 8)) > 0.01f) return 0;
    }
    /* Outside hero states 0x62 and 0x63 the hero must be almost still. */
    if ((unsigned int)(D_00189E20_b0898.mode - 0x62) >= 2 && D_00189E20_b0898.speed > 0.016666668f) return 0;
    if (*(int *)(settings + 0xC) >= 0) {
        if (D_00189E20_b0898.mode == 0x62 && vec_distance_xy(D_00189E20_b0898.position, g_aranos_launch_poses[*(int *)(settings + 0xC)].pos) < 3.0f) return 1;
        if (IsPointInCuboid(g_hero_position, *(int *)(settings + 0xC))) return 1;
    }
    if (*(int *)(settings + 0x10) >= 0) {
        if (D_00189E20_b0898.mode == 0x62 && vec_distance_xy(D_00189E20_b0898.position, g_aranos_launch_poses[*(int *)(settings + 0x10)].pos) < 3.0f) return 1;
        if (coll_point_inside_record_volume(g_hero_position, *(int *)(settings + 0x10))) return 1;
    }
    if (*(int *)(settings + 8) >= 0) {
        if (D_00189E20_b0898.mode == 0x62 && vec_distance_xy(D_00189E20_b0898.position, g_aranos_launch_poses[*(int *)(settings + 8)].pos) < 3.0f) return 1;
        if (coll_is_point_inside_unit_sphere(g_hero_position, *(int *)(settings + 8))) return 1;
    }
    *(short *)(settings + 0x26) = 1;
    return 0;
}
