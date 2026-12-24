#include "structs/particle.h"
#include "vector_math.h"

typedef int Quad __attribute__((mode(TI)));

/* FallingDrop.kind */
enum {
    DROP_MAKES_PUFF = 1, /* it leaves a puff where it lands */
    DROP_PUFF = 3
};

/* The type's own data, at Particle.data. */
typedef struct {
    f32 velocity[3];
    f32 floor_z; /* it has landed below this */
    s32 color_start;
    s32 color_end;
    s16 life; /* what the timer started with */
    s16 kind;
} FallingDrop;

/* What each kind of drop loses in upward speed each frame. */
typedef struct {
    f32 by_kind[4];
} GravityTable;

extern int moby_forward_two_values_and_amount(int from, int to, float amount);
extern float g_frame_time_scale __attribute__((sda));
extern char g_camera_eye_state[];
/* KEPT: size comes before life here; the order in part_spawn_falling_drop's definition gives other code. */
extern char *part_spawn_falling_drop(void *position, void *velocity, int color, int color_end, float size, int life,
                                     int kind);
extern GravityTable g_falling_drop_gravity;

/* Updates a falling drop: it changes colour, fades near its end and near the camera, and is gone when it lands. One
   kind leaves a puff there. */
void part_update_falling_drop(Particle *particle)
{
    FallingDrop *drop = (FallingDrop *)particle->data;
    float *position;
    struct {
        Quad unused_position;
        GravityTable gravity;
    } local;
    float amount;
    float camera_distance;
    float size;
    int color;
    int alpha;
    int color_end;
    int kind;

    local.gravity = g_falling_drop_gravity;
    /* Puffs go twice as fast when the game is short of frame time (assumed). */
    if ((drop->kind == DROP_PUFF) && (g_frame_time_scale > 0.95f)) {
        FastDecTimer(&particle->timer);
    }
    if (FastDecTimer(&particle->timer)) {
        part_kill(particle);
        return;
    }
    position = particle->position;
    amount = IntToFloat(particle->timer);
    particle->color = moby_forward_two_values_and_amount(drop->color_end, drop->color_start,
                                                         amount / IntToFloat(drop->life));
    alpha = particle->color >> 24;
    camera_distance = fast_vec_dist(position, g_camera_eye_state);
    if (particle->timer < 6) {
        alpha = alpha * particle->timer / 6;
    }
    if (camera_distance < 4.0f) {
        part_kill(particle);
        return;
    }
    if (camera_distance < 8.0f) {
        alpha = FloatToInt(IntToFloat(alpha) * (camera_distance - 4.0f) * 0.25f);
    }
    particle->color = (alpha << 24) | (particle->color & PARTICLE_RGB);
    FastVecAdd(position, position, drop->velocity);
    kind = drop->kind;
    drop->velocity[2] -= local.gravity.by_kind[kind];
    /* KEPT: nothing reads this copy, but the game makes it. */
    qcopy(&local.unused_position, position);
    if (particle->position[2] < drop->floor_z) {
        if (kind == DROP_MAKES_PUFF) {
            amount = math_random_float_range(0.25f, 1.0f);
            color = moby_forward_two_values_and_amount(0x7F000000, 0x7F182030, amount);
            amount = math_random_float_range(0.5f, 1.0f);
            color_end = moby_forward_two_values_and_amount(0, 0x5F5F5F, amount);
            drop->velocity[2] = 0.0f;
            size = math_random_float_range(200000.0f, 300000.0f);
            part_spawn_falling_drop(position, drop->velocity, color, color_end, size, math_random_int_range(90, 150),
                                    DROP_PUFF);
        }
        part_kill(particle);
    } else {
        particle->spin++;
    }
}
