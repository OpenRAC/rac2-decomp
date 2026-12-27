#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/collision.h"

extern float g_enemy_snap_anim_blend __attribute__((sda));
extern VecQuad g_coll_line_hit_point_2;
extern void moby_play_anim_and_link_pal(char *moby, int arg1, int arg2, int arg3, int arg4, float arg5);
extern void mothership_project_point_onto_surface(VecQuad *, float);

/* Starts the snap animation and, if asked, moves the moby down to the ground below it (moby is reused as the pointer to b, as retail does). (PAL) */
void enemy_snap_to_ground_pal(Moby *mobyOrProbeEnd, int snapToGround) {
    VecQuad probeStart;
    VecQuad probeEnd;
    VecQuad *probeStartPtr;

    if ((unsigned char)(mobyOrProbeEnd->next_seq - 5) >= 2 && mobyOrProbeEnd->state != 2)
        moby_play_anim_and_link_pal(mobyOrProbeEnd, 5, 0, 5, 1, g_enemy_snap_anim_blend);
    if (snapToGround != 0) {
        VecQuad *posPtr = (VecQuad *)mobyOrProbeEnd->position;

        /* ray_start's address is formed between the two copies, where retail has it. */
        probeStartPtr = &probeStart;
        probeStart = *posPtr;
        mobyOrProbeEnd = (char *)&probeEnd;
        probeEnd = *posPtr;
        mothership_project_point_onto_surface((VecQuad *)mobyOrProbeEnd, -2.0f);
        mothership_project_point_onto_surface(probeStartPtr, 0.1f);
        if (CollLine((VecQuad *)mobyOrProbeEnd, probeStartPtr, 0x12, 0, 0) != 0)
            *posPtr = g_coll_line_hit_point_2;
    }
}
