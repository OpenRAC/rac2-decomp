#include "common.h"
#include "structs/moby.h"

/* func_L02_004216F0 is a unit of its own: it needs the opt-in quadword-copy profile and its
   scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier, config/cflags.txt), which give retail's grouped `lq`/`sq`
   with register addresses and keep the instructions around the copy on their own side of it;
   -g gives the two nops retail has before its `div.s` (a -g unit's line labels). */

typedef int TI128 __attribute__((mode(TI)));

extern void vec_scale_to_length(void *, void *, float);
extern void FastVecCross(void *, void *, void *);
extern int FloatToInt(float);
extern float IntToFloat(int);
extern void moby_rebuild_frame_from_transform(u8 *);
extern int PlayMobySound(int, int, void *);
extern char g_hero_state_block[];
extern float g_projectile_start_value __attribute__((sda));
extern float g_projectile_l02_speed __attribute__((sda));
extern float g_projectile_range __attribute__((sda));

/* Creates a new moving object (moby class 3336) at the given position, aimed along the given direction, and starts it. Returns the new object, or 0 if none could be made. */
u8 *projectile_l02_spawn(u8 *position, int owner, u8 *direction, float speed) {
    Moby *spawned = CreateMoby(0xD08 /* moby class 3336 */);
    u8 *vars;
    int steps;
    float frameTime;

    if (spawned != 0) {
        spawned->state = 0;
        spawned->update_dist = 0xFF;
        frameTime = g_projectile_l02_speed * 0.016666668f;
        vars = spawned->pvars;
        *(float *)(vars + 0x64) = speed;
        vec_scale_to_length(vars + 0x40, direction, frameTime);
        *(TI128 *)spawned->position = *(TI128 *)position;
        *(TI128 *)spawned->rot_rows = *(TI128 *)(vars + 0x40);
        FastVecCross(spawned->rot_rows[1], spawned->rot_rows, g_hero_state_block);
        vec_scale_to_length(spawned->rot_rows[1], spawned->rot_rows[1], -1.0f);
        FastVecCross(spawned->rot_rows[2], spawned->rot_rows[1], spawned->rot_rows);
        frameTime = g_projectile_l02_speed * 0.016666668f;
        steps = FloatToInt(g_projectile_range / frameTime);
        *(int *)(vars + 0x58) = steps;
        *(float *)(vars + 0x5C) = 1.0f / IntToFloat(steps);
        *(int *)(vars + 0x50) = owner;
        spawned->state = 0;
        *(float *)(vars + 0x60) = g_projectile_start_value;
        moby_rebuild_frame_from_transform(spawned);
        PlayMobySound(1, 0, spawned);
    }
    return spawned;
}
