#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"

typedef struct RotorPath {
    int count;
    char pad04[12];
    float points[0][4];
} RotorPath;
typedef struct RotorState {
      char pad00[0x35];
      u8 f35;
      char pad36[0x1A];
      float aim[4];
      int f60;
      char pad64[0x9C];
      float points[13][4];
      float old_points[13][4];
      char pad2A0[0x10];
      int choices[4][4];
      char pad2F0[0x30];
      int path_index;
      RotorPath *path;
      char pad328[8];
      int records[10];
      int linked;
      char pad35C[0xC];
      int projectile_class;
      char pad36C[4];
      s16 path_point;
      char pad372[2];
      s16 projectile_index;
      s16 projectile_delay;
      s16 rope_count;
      u16 toggle;
      char pad37C[4];
      u8 disabled[10];
} RotorState;
typedef struct RotorAxis {
    float x, y, z;
    int w;
} RotorAxis;
typedef struct RotorObject {
      char pad00[0x10];
      float pos[4];
      u8 mode;
      char pad21[0x13];
      u16 flags;
      char pad36[0x32];
      RotorState *state;
      char pad6C[0x4C];
      int fB8;
      char padBC[4];
      RotorAxis basis[3];
} RotorObject;
extern LevelPath *g_paths_l11[];
extern int g_moby_pool_start_l11 __attribute__((sda));
#define ROTOR_RECORD(index) ((RotorObject *)(D_L11_001B359C + ((index) << 8)))
#define LISTED_RECORD(obj, i) ROTOR_RECORD((obj)->state->records[i])
extern void joba_shot_init(char *, void *, int, int, void *, void *, int, float, float);

/* Emits a projectile from the next enabled record, with a fifteen-frame delay. */
void chain_creature_fire_projectile_pal(RotorObject *obj)
{
    float pos[4];
    float matrix[4][4];
    float offset[4];
    float velocity[4];
    float jitter[4];
    float to_target[4];
    RotorState *state = obj->state;
    char *projectile;

    if (state->projectile_index == -1)
        return;

    while (state->disabled[state->projectile_index])
        ++state->projectile_index;
    if (state->projectile_index >= 10) {
        state->projectile_index = -1;
        return;
    }
    if (!FastDecTimer(&state->projectile_delay))
        return;

    moby_transform_joint_to_world(LISTED_RECORD(obj, state->projectile_index), 0, pos);
    moby_transform_joint_point(LISTED_RECORD(obj, state->projectile_index), 0, matrix);
    vec_scale_to_length(offset, matrix[2], -0.3f);
    FastVecAdd(pos, pos, offset);

    vec_random_direction(jitter, PAL_SPEED(PER_SEC(1)), 0.060000002f);
    jitter[2] = -PAL_SPEED(PER_SEC(5));
    qcopy_nc(velocity, jitter);
    FastVecSub(to_target, state->aim, pos);
    vec_scale_to_length(to_target, to_target, PAL_SPEED(PER_SEC(20)));
    FastVecAdd(velocity, velocity, to_target);

    projectile = moby_find_active_in_group(state->projectile_class);
    if (projectile)
        joba_shot_init(projectile, LISTED_RECORD(obj, state->projectile_index), obj->fB8,
                          state->f60, pos, velocity, 120, 0.004f, state->f35);
    ++state->projectile_index;
    state->projectile_delay = 12;
}
