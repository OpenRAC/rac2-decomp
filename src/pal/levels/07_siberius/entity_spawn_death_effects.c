#include "common.h"
#include "pal_frames.h"
#include "game/moby.h"
#include "game/audio.h"
#include "vector_math.h"

#include "pvars/siberius_entity_actions.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void SetDeathBits_pal(char *, int, int);
extern char *SpawnExplosion_pal(VecQuad *, int, int, int, int, int, int, int, float, float, int, int, int,
                          void *);
extern void part_spawn_masked_debris_pal(char *, int, VecQuad *, float, float, float, float, int);

/* Arm the object's mode, then set up its position and hand it to the launcher.
   part_spawn_masked_debris_pal's integer mask is its last parameter, and this compiler sets the
   arguments up in parameter order: the mask's store then comes after the four
   float copies, in the call's delay slot, as the retail has it. */
void entity_spawn_death_effects_pal(Moby *moby)
{
    SiberiusEntityActionsVars *vars;
    VecQuad burst_pos[1];
    VecQuad impulse;

    vars = moby->pvars;
    moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
    moby->collision = 0;
    group_destroy_attached_parts(moby, &vars->first_blade);
    SetDeathBits_pal(moby, 0, 3);
    burst_pos[0] = 0;
    ((float *)burst_pos)[2] = 0.75f;
    matrix_mul_vec3(burst_pos, burst_pos, moby->rot_rows);
    FastVecAdd(burst_pos, burst_pos, moby->position);
    SpawnExplosion_pal(burst_pos, 0, 25, 20, 20, 20, 45, 1, 0.6f, 20.0f, 1, 0, 0, vars->platform);
    PlayMobySound(6, 0, moby);
    vec_scale_to_length(&impulse, vars->reaction.velocity, 0.060000002f);
    part_spawn_masked_debris_pal(moby, 1016, &impulse, 3.0f, 6.0f, 3.0f, 6.0f, 255);
}

extern void *part_spawn_between_points_depth_push(char *, int, int, char *, int, int, int);

/* Arm the object's mode ten and hand it to the shared launcher. */
void entity_launch_member_a_pal(Moby *moby, int from_pos, int to_pos, int owner, int flag)
{
    int random_value;

    moby_set_state(moby, SIBERIUS_ENTITY_GETS_UP, -1);
    moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
    moby->collision = moby->pclass->collision;
    random_value = PAL_FRAMES(math_random_int_range(0x2D, 0x4B));
    part_spawn_between_points_depth_push(moby, from_pos, to_pos, moby->rot, random_value, owner, flag);
}
