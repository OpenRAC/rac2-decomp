#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_enemy_snap_anim_blend __attribute__((sda));
extern VecQuad g_coll_line_hit_point_2;
extern void moby_play_anim_and_link_pal(char *arg0, int arg1, int arg2, int arg3, int arg4, float arg5);
extern void mothership_project_point_onto_surface(VecQuad *, float);
extern int CollLine(VecQuad *, VecQuad *, int, int, int);

/* Starts the snap animation and, if asked, moves the moby down to the ground below it (moby is reused as the pointer to b, as retail does). (PAL) */
void enemy_snap_to_ground_pal(Moby *moby, int snap) {
    VecQuad ray_end;
    VecQuad ray_start;
    VecQuad *ray_end_ptr;

    if ((unsigned char)(moby->next_seq - 5) >= 2 && moby->state != 2)
        moby_play_anim_and_link_pal(moby, 5, 0, 5, 1, g_enemy_snap_anim_blend);
    if (snap != 0) {
        VecQuad *pos = (VecQuad *)moby->position;

        /* ray_start's address is formed between the two copies, where retail has it. */
        ray_end_ptr = &ray_end;
        ray_end = *pos;
        moby = (char *)&ray_start;
        ray_start = *pos;
        mothership_project_point_onto_surface((VecQuad *)moby, -2.0f);
        mothership_project_point_onto_surface(ray_end_ptr, 0.1f);
        if (CollLine((VecQuad *)moby, ray_end_ptr, 0x12, 0, 0) != 0)
            *pos = g_coll_line_hit_point_2;
    }
}
