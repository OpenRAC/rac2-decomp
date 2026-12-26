/* KEPT: the qcopy options (config/cflags.txt) keep retail's 16-byte copies. */
#include "common.h"
#include "structs/moby.h"
#include "structs/vector.h"


/* Moby.pvars of the class that is spawned here. */
typedef struct {
    /* 0x00 */ f32 velocity[4];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ f32 pitch_speed;
    /* 0x18 */ f32 yaw_speed;
    /* 0x1C */ u8 unk_1C[0x24];
    /* 0x40 */ Moby *owner;
    /* 0x44 */ u8 unk_44[0x18];
    /* 0x5C */ s32 unk_5C;
} ChunkVars;

#define CHUNK_CLASS 3031
#define DEGREES_PER_SECOND 0.00029088825f /* radians each frame */

extern float math_random_signed_float_range(float low, float high);
extern void func_002A0F48(Moby *moby);

/* Spawns a flying chunk of half its size that turns 180 to 360 degrees a second, either way. It returns the moby, or 0
   when there is no room. */
Moby *part_spawn_flying_chunk_a(Moby *owner, void *position, void *velocity)
{
    Moby *moby = CreateMoby(CHUNK_CLASS);
    ChunkVars *vars;
    int always;

    if (moby != 0) {
        vars = moby->pvars;
        vars->owner = owner;
        *(VecQuad *)moby->position = *(VecQuad *)position;
        *(VecQuad *)vars->velocity = *(VecQuad *)velocity;
        vars->unk_10 = 0;
        vars->pitch_speed = math_random_signed_float_range(180.0f, 360.0f) * DEGREES_PER_SECOND;
        vars->yaw_speed = math_random_signed_float_range(180.0f, 360.0f) * DEGREES_PER_SECOND;
        always = 255;
        moby->draw_dist = always;
        moby->update_dist = always;
        moby->scale *= 0.5f;
        moby->state = 0;
        vars->unk_5C = 30;
        func_002A0F48(moby);
    }
    return moby;
}
