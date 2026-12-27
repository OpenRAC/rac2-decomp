/* Updates the active interpolation records owned by this object. */
#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/particle.h"
#include "pvars/feltzin_enemy_c.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/hero.h"
#include "structs/flight_motion.h"
#include "game/collision.h"
#include "structs/camera.h"
#include "globals/beam_entry.h"
#include "structs/collision.h"
#include "structs/space_mission.h"

extern BeamEntry g_beam_records[];
extern CameraSystem g_camera_l05;
extern CollisionHit g_collision_hit_l05;
extern SpaceMissionState g_space_mission_state_l05;
extern char g_beam_burst_colors[8];
/* The particle spawner (position, kind, velocity, color, count; four floats): the floats are
   declared first, each register bank keeps its order (a0-t0, f12-f15). */
extern Particle *SpawnSpinningSparkParticle(char *, float, float, float, float, int, char *, int, int);

/* Moves every beam record this object owns toward the hero, releases finished ones, and shakes the camera the first time a beam hits the hero. */
void beam_update_records(char *obj)
{
    char aim_point[16] __attribute__((aligned(16)));
    char lift[16] __attribute__((aligned(16)));
    int i;
    char *position;
    for (i = 0; i < 128; i++) {
        BeamEntry *record = &g_beam_records[i];
        FlightMotion *state;
        if (record->owner != obj) continue;
        position = (char *)&record->position;
        state = moby_get_flight_motion(obj);
        if (g_space_mission_state_l05.cease_fire == 1 || state->is_active == 0) {
            record->owner = 0;
            continue;
        }
        moby_transform_joint_to_world(obj, 0, &record->origin);
        qcopy(aim_point, *(char **)(&state->target) + 0x10);
        FastVecAdd(aim_point, &record->offset, aim_point);
        FastVecScale(lift, *(char **)(&state->target) + 0xC0, 0.5f);
        FastVecSub(aim_point, aim_point, lift);
        switch (record->mode) {
        case 0: {
            float distance;
            qcopy(position, &record->origin);
            lerp_vector((char *)&record->next, record, aim_point, record->progress);
            distance = fast_vec_dist((char *)&record->origin, aim_point);
            if (distance > 64.0f) distance = 64.0f;
            else if (distance < 1.0f) distance = 1.0f;
            record->progress += 2.0f / distance;
            if (record->progress >= 1.0f) {
                record->progress = 1.0f;
                record->mode = 1;
            }
            break;
        }
        case 1:
            qcopy((char *)&record->next, aim_point);
            lerp_vector(record, aim_point, &record->origin, record->progress);
            record->progress -= 0.25f;
            if (record->progress <= 0.0f) record->owner = 0;
            break;
        }
        if (record->hit == 0 && CollLine(record, &record->next, 4, obj, 0)) {
            Moby *hit = g_collision_hit_l05.moby;
            if (hit && hit->oclass == MOBY_CLASS_EQUIPMENT_HOLDER) {
                g_camera_l05.shake[0].frames = 30;
                g_camera_l05.shake[0].amplitude = 0.05f;
                g_camera_l05.shake[0].frames_max = 0;
                hero_apply_damage(1.0f);
                record->hit = 1;
            }
        }
    }
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 pad_08[0x14];
    /* 0x1C */ f32 unk_1C;
} BeamFireBurstData;

/* Once the record has a target and the state+0x268 countdown is clear: casts a ray over five
   times the offset to the target (shaking the camera on a 0xFBF hit), emits three random particles from
   the object's origin and restarts the countdown at 4. */
void beam_fire_burst(Moby *object)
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
        float speed = PER_SEC(35);
        qcopy_nc(pos, position);
        vec_scale_to_length(velocity, delta, speed);
    }

    vec_scale_to_length(end, delta, 5.0f);
    FastVecAdd(end, end, position);
    if (CollLine(position, end, 0, object, 0)) {
        Moby *hit = g_collision_hit_l05.moby;
        if (hit && hit->oclass == MOBY_CLASS_EQUIPMENT_HOLDER) {
            g_camera_l05.shake[0].amplitude = 0.05f;
            g_camera_l05.shake[0].frames = 30;
            g_camera_l05.shake[0].frames_max = 0;
            hero_apply_damage(1.0f);
        }
    }
    moby_transform_joint_to_world(object, 0, origin);
    {
        float scale = 1.0f, size = 210000.0f;
        for (i = 0; i < 3; i++) {
            int kind = math_random_int_range(1, 5);
            Particle *particle = SpawnSpinningSparkParticle(origin, 0.0f, scale, 1.01f, math_random_float_range(0.25f, scale) * size,
                                           kind, velocity, 0x5A182, 1);
            __builtin_memcpy(colors, g_beam_burst_colors, 8);
            if (particle) {
                BeamFireBurstData *data = particle->data;
                {
                    int index = rand() % 2;
                    particle->blend = colors[index * 4];
                }
                particle->timer = 0x23;
                particle->draw_range = FloatToInt(4.0f) + 0x40;
                {
                    float value = IntToFloat(5);
                    data->unk_04 = 3;
                    data->unk_1C = value;
                }
                ((u8 *)data)[0xA] = math_random_int_range(0x40, 0x80);
                ((u8 *)data)[0xB] = (particle->timer);
            }
        }
    }
    state->delay = 4;
}
