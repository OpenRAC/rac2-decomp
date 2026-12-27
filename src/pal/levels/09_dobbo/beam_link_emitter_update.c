#include "common.h"
#include "structs/level_chunks.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/animation.h"
#include "moby_classes.h"

#include "structs/moby.h"
#include "structs/vector.h"

/* beam_link_emitter_update_pal, the PAL copy of UpdateBeamLinkEmitter: the same C, where the reloaded
   timers are scaled to 50 Hz and the frame time 1/60 becomes 0.02. */

extern LevelChunks g_level_chunks_l09;

struct DobboMoby;
extern void counter_tick_release_sounds(unsigned char *);
extern void dobbo_handle_damage_pal(unsigned char *);
extern struct DobboMoby *spawn_beam_link_pal(void *, void *, struct DobboMoby *, struct DobboMoby *,
                                           int, float, float, float);
extern int ReserveDobboPairSlot(unsigned char *, unsigned char *, int, int);

/* Updates the beam-link emitter; outside the region limits it does nothing. The mode byte at
   +0x95 can move it to state 1 or 0, then the state at +0x20 runs the cycle: 1 waits for the
   timer at +0x92, then moves to 2; 2 waits for the animation flag, reloads the timer, plays
   sound 2 and spawns three pairs of beam links (class 0xD09) at joints i and i + 1, keeping a
   pair only when both links spawned, then moves to 3; 3 waits for the timer and moves to 4; 4
   moves back to 1 once the animation flag is set; 5 does the same to 4; and 6 destroys the
   emitter in an explosion. Every state but 6 then steps the emitter's counter and timers. */
void beam_link_emitter_update_pal(Moby *moby)
{
    unsigned char *vars;
    Moby *first_link;
    unsigned char *second_link;
    Vec4 point, direction;
    int i;

    if (g_level_chunks_l09.count) {
        if (moby->position[2] < g_level_chunks_l09.plane_points[0][2] && g_level_chunks_l09.current == 1)
            return;
        if (g_level_chunks_l09.plane_points[0][2] < moby->position[2] && g_level_chunks_l09.current == 0)
            return;
        if (g_level_chunks_l09.count == 2) {
            if (g_level_chunks_l09.plane_points[1][2] < moby->position[2] && g_level_chunks_l09.current == 1)
                return;
            if (moby->position[2] < g_level_chunks_l09.plane_points[1][2] && g_level_chunks_l09.current == 2)
                return;
        }
    }
    vars = moby->pvars;
    dobbo_handle_damage_pal(moby);
    /* the jump table has entries 0 to 4; 0, 3 and 4 do nothing */
    switch (moby->behavior) {
    case 0:
    case 3:
    case 4:
        break;
    case 1:
        if (*(int *)(vars + 0x64) == 1) {
            *(int *)(vars + 0x8C) = *(int *)(vars + 0xA4);
            moby_set_state(moby, 1, 2);
        }
        break;
    case 2:
        if (*(int *)(vars + 0x64) != 1 && moby->state == 1) {
            *(int *)(vars + 0x8C) = *(int *)(vars + 0xA8);
            if (moby->next_seq)
                anim_start_blended(moby, 0, 0, 3);
            moby_set_state(moby, 0, 1);
        }
        break;
    }
    /* the jump table starts at state 0, which only steps the timers */
    switch (moby->state) {
    case 0:
        break;
    case 1:
        if (!*(short *)(vars + 0x92)) {
            if (moby->next_seq != 1)
                anim_start_blended(moby, 1, 0, 3);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            *(short *)(vars + 0x92) = ((s32)*(short *)(vars + 0x9C) * 5 + 2) / 6;
            if (moby->next_seq != 2)
                anim_start_blended(moby, 2, 0, 3);
            PlayMobySound(2, 0, moby);
            for (i = 0; i < 6; i += 2) {
                vec_scale_to_length(&direction, moby->rot_rows, *(float *)(vars + 0x98) * 0.020000001f);
                moby_transform_joint_to_world(moby, i, &point);
                first_link = (unsigned char *)spawn_beam_link_pal(&point, &direction,
                    (struct DobboMoby *)moby, 0, (i / 2) * *(short *)(vars + 0xA0) + *(short *)(vars + 0xA2),
                    *(float *)(vars + 0x94), (float)vars[0x34], *(float *)(vars + 0x80));
                if (first_link && first_link->oclass == MOBY_CLASS_BEAM_LINK && first_link->state != MOBY_FREE && first_link->state != MOBY_DELETED) {
                    moby_transform_joint_to_world(moby, i + 1, &point);
                    second_link = (unsigned char *)spawn_beam_link_pal(&point, &direction,
                        (struct DobboMoby *)moby, (struct DobboMoby *)first_link,
                        (i / 2) * *(short *)(vars + 0xA0) + *(short *)(vars + 0xA2),
                        *(float *)(vars + 0x94), (float)vars[0x34], *(float *)(vars + 0x80));
                    /* the first link's partner */
                    *(unsigned char **)(first_link->pvars + 0x24) = second_link;
                    if (second_link && ((Moby *)second_link)->oclass == MOBY_CLASS_BEAM_LINK && second_link[0x20] != MOBY_FREE &&
                        second_link[0x20] != MOBY_DELETED)
                        ReserveDobboPairSlot(first_link, second_link, 1, 0);
                    else
                        DeleteMoby(first_link);
                }
            }
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        if (!*(short *)(vars + 0x92)) {
            *(short *)(vars + 0x92) = ((s32)*(short *)(vars + 0x9E) * 5 + 2) / 6;
            if (moby->next_seq != 3)
                anim_start_blended(moby, 3, 0, 3);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq)
                anim_start_blended(moby, 0, 0, 3);
            moby_set_state(moby, 1, -1);
        }
        break;
    case 5:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            *(int *)(vars + 0x8C) = *(int *)(vars + 0xA4);
            *(short *)(vars + 0x92) = ((s32)*(short *)(vars + 0x9E) * 5 + 2) / 6;
            if (moby->next_seq != 3)
                anim_start_blended(moby, 3, 0, 1);
            moby_set_state(moby, 4, -1);
        }
        break;
    case 6:
        SetDeathBits(moby, 0, 3);
        moby_transform_joint_to_world(moby, 6, &direction);
        FastVecSub(&point, &direction, moby->position);
        SpawnExplosionEffects(moby, &point, &direction, 0, 0, 10, 3, 16, 4, 2, 9, 1, -1, 15, 1, 1, -1, 0,
                      0x810001);
        PlayMobySound(3, 0, moby);
        DeleteMoby(moby);
        return;
    }
    counter_tick_release_sounds(moby);
}
