#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* func_PAL_L09_003F4B40, the PAL copy of func_L09_003F04D0: the same C, where the reloaded
   timers are scaled to 50 Hz and the frame time 1/60 becomes 0.02. */

/* Region limits of the level: while `mode` is set, an object on the wrong side of `low` (or,
   in mode 2, of `high`) is not updated. */
typedef struct {
    int side;
    char pad04[8];
    int mode;
    char pad10[0x18];
    float low;
    char pad2C[0xC];
    float high;
} DobboLimits;
extern DobboLimits g_dobbo_limits;


struct DobboMoby;
extern void counter_tick_release_sounds(unsigned char *);
extern void dobbo_handle_damage_pal(unsigned char *);
extern int PlayMobySound(int, int, void *);
extern void DeleteMoby(void *);
extern void SetDeathBits(void *, int, int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void func_002A7750_3(unsigned char *, int, int);
extern void anim_start_blended(unsigned char *, int, int, int);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float,
                          float, int, float, int, int, int, int, int);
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

    if (g_dobbo_limits.mode) {
        if (moby->position[2] < g_dobbo_limits.low && g_dobbo_limits.side == 1)
            return;
        if (g_dobbo_limits.low < moby->position[2] && g_dobbo_limits.side == 0)
            return;
        if (g_dobbo_limits.mode == 2) {
            if (g_dobbo_limits.high < moby->position[2] && g_dobbo_limits.side == 1)
                return;
            if (moby->position[2] < g_dobbo_limits.high && g_dobbo_limits.side == 2)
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
            func_002A7750_3(moby, 1, 2);
        }
        break;
    case 2:
        if (*(int *)(vars + 0x64) != 1 && moby->state == 1) {
            *(int *)(vars + 0x8C) = *(int *)(vars + 0xA8);
            if (moby->next_seq)
                anim_start_blended(moby, 0, 0, 3);
            func_002A7750_3(moby, 0, 1);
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
            func_002A7750_3(moby, 2, -1);
        }
        break;
    case 2:
        if (moby->anim_flags & 2) {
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
                if (first_link && first_link->oclass == 0xD09 && first_link->state != 254 && first_link->state != 253) {
                    moby_transform_joint_to_world(moby, i + 1, &point);
                    second_link = (unsigned char *)spawn_beam_link_pal(&point, &direction,
                        (struct DobboMoby *)moby, (struct DobboMoby *)first_link,
                        (i / 2) * *(short *)(vars + 0xA0) + *(short *)(vars + 0xA2),
                        *(float *)(vars + 0x94), (float)vars[0x34], *(float *)(vars + 0x80));
                    /* the first link's partner */
                    *(unsigned char **)(first_link->pvars + 0x24) = second_link;
                    if (second_link && *(short *)(second_link + 0xAA) == 0xD09 && second_link[0x20] != 254 &&
                        second_link[0x20] != 253)
                        ReserveDobboPairSlot(first_link, second_link, 1, 0);
                    else
                        DeleteMoby(first_link);
                }
            }
            func_002A7750_3(moby, 3, -1);
        }
        break;
    case 3:
        if (!*(short *)(vars + 0x92)) {
            *(short *)(vars + 0x92) = ((s32)*(short *)(vars + 0x9E) * 5 + 2) / 6;
            if (moby->next_seq != 3)
                anim_start_blended(moby, 3, 0, 3);
            func_002A7750_3(moby, 4, -1);
        }
        break;
    case 4:
        if (moby->anim_flags & 2) {
            if (moby->next_seq)
                anim_start_blended(moby, 0, 0, 3);
            func_002A7750_3(moby, 1, -1);
        }
        break;
    case 5:
        if (moby->anim_flags & 2) {
            *(int *)(vars + 0x8C) = *(int *)(vars + 0xA4);
            *(short *)(vars + 0x92) = ((s32)*(short *)(vars + 0x9E) * 5 + 2) / 6;
            if (moby->next_seq != 3)
                anim_start_blended(moby, 3, 0, 1);
            func_002A7750_3(moby, 4, -1);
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
