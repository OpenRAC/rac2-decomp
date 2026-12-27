#include "common.h"
#include "pal_units.h"
#include "moby_classes.h"
#include "structs/particle.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/math.h"
#include "structs/camera.h"
#include "structs/collision.h"

#include "pvars/feltzin_enemy_c.h"
#include "structs/moby.h"
#include "structs/flight_motion.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x14];
    /* 0x1C */ f32 unk_1C;
} BeamFireBurstData;

extern CameraSystem g_camera_l05;
extern CollisionHit g_collision_hit_l05;
extern void hero_apply_damage_pal(float value);
extern char g_beam_burst_colors[8];
extern char *SpawnSpinningSparkParticle_pal(char *, float, float, float, float, int, char *, int, int);

/* Once the record has a target and the state+0x268 countdown is clear: casts a ray over five
   times the offset to the target (shaking the camera on a 0xFBF hit), emits three random particles from
   the object's origin and restarts the countdown at 4. */
void beam_fire_burst_pal(Moby *object)
{
    char delta[16] __attribute__((aligned(16)));
    char pos[16] __attribute__((aligned(16)));
    char velocity[16] __attribute__((aligned(16)));
    char end[16] __attribute__((aligned(16)));
    char origin[16] __attribute__((aligned(16)));
    char colors[8];
    FeltzinEnemyCVars *state = object->pvars;
    FlightMotion *target_info = moby_get_flight_motion(object);
    int i;
    char *position;
    if (!target_info || !*(char **)(&target_info->target) || state->delay) return;
    position = object->position;
    FastVecSub(delta, *(char **)(&target_info->target) + 0x10, position);
    {
        float speed = PAL_SPEED(PER_SEC(35));
        qcopy_nc(pos, position);
        vec_scale_to_length(velocity, delta, speed);
    }

    vec_scale_to_length(end, delta, 5.0f);
    FastVecAdd(end, end, position);
    if (CollLine(position, end, 0, object, 0)) {
        Moby *hit = g_collision_hit_l05.moby;
        if (hit && hit->oclass == MOBY_CLASS_EQUIPMENT_HOLDER) {
            g_camera_l05.shake[0].amplitude = 0.05f;
            g_camera_l05.shake[0].frames = 25;
            g_camera_l05.shake[0].frames_max = 0;
            hero_apply_damage_pal(1.0f);
        }
    }
    moby_transform_joint_to_world(object, 0, origin);
    {
        float scale = 1.0f, size = 210000.0f;
        for (i = 0; i < 3; i++) {
            int kind = math_random_int_range(1, 5);
            Particle *particle = SpawnSpinningSparkParticle_pal(origin, 0.0f, scale, 1.01f, math_random_float_range(0.25f, scale) * size,
                                           kind, velocity, 0x5A182, 1);
            __builtin_memcpy(colors, g_beam_burst_colors, 8);
            if (particle) {
                BeamFireBurstData *data = particle->data;
                {
                    int index = rand() % 2;
                    particle->blend = colors[index * 4];
                }
                particle->timer = 0x1D;
                particle->draw_range = FloatToInt(4.0f) + 0x40;
                {
                    float value = IntToFloat(4);
                    data->unk_04 = 3;
                    data->unk_1C = value;
                }
                ((u8 *)data)[0xA] = math_random_int_range(0x40, 0x80);
                ((u8 *)data)[0xB] = (particle->timer);
            }
        }
    }
    state->delay = 3;
}
