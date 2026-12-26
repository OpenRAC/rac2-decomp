#include "common.h"
#include "pal_units.h"
#include "enums/game_mode.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/render.h"
#include "game/math.h"
#include "game/particles.h"

#include "structs/vector.h"
typedef struct { unsigned char header[16]; Vec4 position, velocity_floor; } FallingParticle_C4B50;
extern float g_particle_ground_vector[];
extern float g_particle_floor_offset;
extern float g_particle_min_floor_height;

/* Particle that falls with gravity and is freed when it leaves the map or sinks below the
   ground height. */
void part_update_falling_ground_pal(FallingParticle_C4B50 *self) {
    Vec4 motion, sample, sample_again;
    float *velocity = self->velocity_floor.f;
    float floor = velocity[3];
    int old_x, old_y;
    if (self->position.f[0] < 0.0f || self->position.f[1] < 0.0f ||
        self->position.f[0] > 512.0f || self->position.f[1] > 512.0f || self->position.f[2] < floor)
        goto expired;
    motion.q = self->velocity_floor.q;
    motion.f[3] = 0.0f;
    old_x = (int)self->position.f[0];
    old_y = (int)self->position.f[1];
    FastVecAdd(self->position.f, self->position.f, motion.f);
    FastVecAdd(self->position.f, self->position.f, g_particle_ground_vector);
    if (old_x != (int)self->position.f[0] || old_y != (int)self->position.f[1]) {
        sample.q = self->position.q;
        if (coll_get_heightmap_height(sample.f) >= g_particle_min_floor_height) {
            sample_again.q = self->position.q;
            floor = coll_get_heightmap_height(sample_again.f);
        } else floor = g_particle_min_floor_height;
        if (self->position.f[2] < floor) goto expired;
    }
    goto update;
expired:
    part_kill(self);
    return;
update:
    motion.f[0] = 0.0f;
    motion.f[1] = 0.0f;
    motion.f[2] = -PAL_ACCEL(PER_SEC_SQ(0.5f));
    motion.f[3] = 0.0f;
    FastVecAdd(velocity, motion.f, velocity);
    velocity[3] = floor + g_particle_floor_offset;
    return;
}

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
void part_update_owner_following_spark_pal(char *self)
{
    float v[4], w[4], m[4];
    SparkMotion_C4D18 *p = (SparkMotion_C4D18 *)(self + 0x20);
    int *rec = p->rec;
    Moby *owner;

    *(float *)(self + 0xC) =
        IntToFloat(*(short *)((char *)rec + 8) * (rec[3] - *(short *)(self + 0xA)) / rec[3]
                      + *(short *)((char *)rec + 0xA)) * 1000.0f;
    v[0] = p->vx;
    v[1] = p->vy;
    v[2] = p->vz;
    FastVecScale(v, v, 0.976f);
    p->vx = v[0];
    p->vy = v[1];
    p->vz = v[2];
    if (g_current_game_mode == GAME_MODE_PLAY) {
        owner = p->owner;
        if (owner != 0 && owner->state != MOBY_FREE && owner->state != MOBY_DELETED) {
            w[0] = p->ox;
            w[1] = p->oy;
            w[2] = p->oz;
            FastVecAdd(w, w, v);
            p->ox = w[0];
            p->oy = w[1];
            p->oz = w[2];
            matrix_mul_vec3(m, w, p->owner + 0xC0);
            FastVecAdd(self + 0x10, p->owner + 0x10, m);
        } else {
            part_kill(self);
            return;
        }
    } else {
        FastVecAdd(self + 0x10, self + 0x10, v);
    }
    *(unsigned char *)(self + 8) = *(unsigned char *)(self + 8) + 1;
    *(int *)(self + 4) = color_tween(rec[1], rec[0], (float)*(short *)(self + 0xA) / IntToFloat(rec[3]));
    if (FastDecTimer((short *)(self + 0xA)) != 0)
        part_kill(self);
}
