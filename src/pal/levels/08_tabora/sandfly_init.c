#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "pvars/sandfly.h"
#include "game/hero.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/collision.h"

#include "structs/moby.h"
#include "structs/vector.h"
#include "game/vehicles.h"

typedef struct Ent Ent;
extern int g_level_frame_count_l08[] __attribute__((sda));
extern LevelPath *g_paths_l08[];
extern void anim_start_blended_pal(void *, int, int, int);
extern void sandfly_pick_random_target(Ent *);

/* Sets up a new Mutant Sandfly: its health, sizes, timers and start position, and its first state (PAL: 50 Hz timings). */
void sandfly_init_pal(Moby *object)
{
    SandflyVars *state = (SandflyVars *)object->pvars;
    float position[4], radius;
    state->info.look_range = FloatToInt(15.0f);
    state->info.look_height = FloatToInt(3.2f);
    state->info.unk_09 = 1;
    if (!g_level_frame_count_l08[0]) **(int * *)&state->group_count=0;
    qcopy(state->goal,object->position);
    vehicle_compute_height_limits((Ent *)object);
    object->position[2]=state->lowest_z;
    qcopy(state->goal,object->position);
    state->update_distance=object->update_dist;
    vec_copy(position, object->position);
    radius=coll_point_depth_in_volumes(position,state->face_box_index_190,state->edge_box_index_198,state->zone,-1);
    if(radius>0) object->update_dist=FloatToInt(radius+2.0f);
    state->update_distance=state->unk_189=object->update_dist;
    vec_copy(position, object->position);
    radius=coll_point_depth_in_volumes(position,state->face_box_index_19C,state->edge_box_index_1A4,state->fly_zone,-1);
    if(radius>0) state->update_distance=FloatToInt(radius+2.0f);
    if(state->unk_1A8!=-1) path_compute_segment_lengths_l01(g_paths_l08[state->unk_1A8]);
    state->blocks.reaction=&state->reaction;
    state->reaction.state=9; state->reaction.behavior=-1;
    state->reaction.flags=0; state->reaction.phase=0;
    state->reaction.big_anim=state->reaction.small_anim=255; state->reaction.tumble_anim=state->reaction.death_anim=5;
    state->reaction.speed=PAL_SPEED(0.25f); state->reaction.rise_speed=PAL_SPEED(PER_SEC(8));
    state->reaction.gravity=0.006f; state->reaction.fall_gravity=0.012f;
    state->reaction.drag=PAL_ACCEL(PER_SEC_SQ(10)); state->reaction.radius=0.3f;
    state->reaction.bounce=0.4f;
    state->reaction.height=0;
    state->reaction.small_top_time=1; state->reaction.small_land_time=3; state->reaction.big_top_time=1; state->reaction.big_land_time=3; state->reaction.death_top_time=1; state->reaction.death_land_time=3; state->reaction.no_motion=1; state->reaction.unk_74=0;
    state->stuck_frames=0; state->info.weight=0; state->info.aim_height=0;
    qcopy(&state->offset_x,object->position);
    state->speed=0;
    switch((unsigned char)state->has_landed) {
    case 0:
        object->position[2]=state->lowest_z-1.7f;
        qcopy(state->goal,object->position); qzero_nc(state->movement);
        object->flags&=~MOBY_IS_TARGET;
        if((unsigned char)object->next_seq!=1) anim_start_blended_pal(object,1,0,3);
        object->in_view=0; object->flags|=MOBY_HIDDEN;
        moby_set_state(object,SANDFLY_WAITS,-1); break;
    case 1:
        object->position[2]=state->lowest_z+2.7f;
        qcopy(state->goal,object->position); qzero_nc(state->movement);
        sandfly_pick_random_target((Ent *)object);
        object->flags|=MOBY_IS_TARGET;
        if((unsigned char)object->next_seq!=1) anim_start_blended_pal(object,1,0,3);
        moby_set_state(object,SANDFLY_WANDERS,0); break;
    case 2:
        qcopy(state->movement,state->reaction.velocity);
        FastVecAdd(object->position,object->position,state->movement);
        qcopy(state->goal,object->position);
        if((unsigned char)object->next_seq!=5) anim_start_blended_pal(object,5,0,3);
        object->in_view=1;
        object->flags=(object->flags|MOBY_IS_TARGET)&~MOBY_HIDDEN;
        moby_set_state(object,SANDFLY_LEAPS,-1); break;
    }
    state->goal[3]=math_random_float_range(0,1);
}
