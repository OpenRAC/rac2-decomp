#include "common.h"
#include "structs/vector.h"

/* func_L23_003C01F8 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give
   retail's grouped `lq`/`sq` with register addresses and keep the instructions around the
   copy on their own side of it. */


extern float g_enemy_snap_anim_blend __attribute__((sda));

extern VecQuad g_coll_line_hit_point_2;

extern void moby_play_anim_and_link(char *arg0, int arg1, int arg2, int arg3, int arg4, float arg5);

extern void mothership_project_point_onto_surface(VecQuad *, float);

extern int CollLine(VecQuad *, VecQuad *, int, int, int);

/* Starts the walking animation when needed, and optionally drops the enemy onto the ground below it. */
void enemy_snap_to_ground(char *mobyOrProbeEnd, int snapToGround) {
    VecQuad probeStart;
    VecQuad probeEnd;
    VecQuad *probeStartPtr;

    if ((unsigned char)(*(unsigned char *)(mobyOrProbeEnd + 0x43) - 5) >= 2 && *(unsigned char *)(mobyOrProbeEnd + 0x20) != 2)
        moby_play_anim_and_link(mobyOrProbeEnd, 5, 0, 6, 1, g_enemy_snap_anim_blend);
    if (snapToGround != 0) {
        VecQuad *posPtr = (VecQuad *)(mobyOrProbeEnd + 0x10);

        /* b's address is formed between the two copies, where retail has it. */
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
