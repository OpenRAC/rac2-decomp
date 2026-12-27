#include "common.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/particles.h"
#include "structs/particle.h"

extern int g_current_game_mode;
typedef struct {
    float vx, vy, vz;    
    char *owner;         
    float ox, oy, oz;    
    int *rec;            
} SparkMotion_C4D18;

/* The velocity decays by 0.98 per frame. While g_current_game_mode is clear the spark
   follows its owner (its offset moved by the velocity, then rotated by the
   owner's matrix at 0xC0) and dies with it; otherwise it drifts. */
void part_update_spark_follow_owner_pal(Particle *self)
{
    float velocity[4], offset[4], rotated[4];
    SparkMotion_C4D18 *motion = (SparkMotion_C4D18 *)(self->data);
    int *rec = motion->rec;
    Moby *owner;

    self->size =
        IntToFloat(*(short *)((char *)rec + 8) * (rec[3] - self->timer) / rec[3]
                      + *(short *)((char *)rec + 0xA)) * 1000.0f;
    velocity[0] = motion->vx;
    velocity[1] = motion->vy;
    velocity[2] = motion->vz;
    FastVecScale(velocity, velocity, 0.976f);
    motion->vx = velocity[0];
    motion->vy = velocity[1];
    motion->vz = velocity[2];
    if (g_current_game_mode == GAME_MODE_PLAY) {
        owner = motion->owner;
        if (owner != 0 && owner->state != MOBY_FREE && owner->state != MOBY_DELETED) {
            offset[0] = motion->ox;
            offset[1] = motion->oy;
            offset[2] = motion->oz;
            FastVecAdd(offset, offset, velocity);
            motion->ox = offset[0];
            motion->oy = offset[1];
            motion->oz = offset[2];
            matrix_mul_vec3(rotated, offset, motion->owner + 0xC0);
            FastVecAdd(self->position, motion->owner + 0x10, rotated);
        } else {
            part_kill(self);
            return;
        }
    } else {
        FastVecAdd(self->position, self->position, velocity);
    }
    self->spin = self->spin + 1;
    self->color = math_lerp_int_fraction(rec[1], rec[0], (float)self->timer / IntToFloat(rec[3]));
    if (FastDecTimer(&self->timer) != 0)
        part_kill(self);
}
