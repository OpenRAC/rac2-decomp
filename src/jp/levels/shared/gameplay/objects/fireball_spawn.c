#include "common.h"
#include "structs/impact.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/checkpoint.h"
#include "pvars/damosel_triggered_mover.h"
#include "pvars/fireball.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"
#include "structs/cuboid.h"
#include "game/moby.h"

extern void hero_detach_from_object_jp(int keep);

extern CheckpointState g_level_checkpoint_l18;

/* A rotation component written through its int/float union: such a store may alias any later load. */
typedef union { int i; float f; } Word;
extern int g_current_map_index;
extern u8 g_saved_mission_flags[];

extern Cuboid *g_cuboids_l18 MACRO_ADDR;
extern Moby *g_moby_pool_start_l18;
extern CameraSystem g_camera_l18 NOT_SDA;
extern void part_spawn_masked_debris(void *, int, void *, float, float, float, float, int);
/* Updates a mover (moby class 4333): it waits for a trigger or a hit, then glides smoothly to its target spot and turn, and flags a linked object when done. */
void triggered_mover_update_l18_jp(Moby *obj)
{
    float oldpos[4] __attribute__((aligned(16)));
    float oldrot[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    DamoselTriggeredMoverVars *state = obj->pvars;
    float ease;
    vec_copy(oldpos, obj->position);
    vec_copy(oldrot, obj->rot);
    switch ((*(&obj->state))) {
    case 0:
        if (state->target_cuboid==-1) {
            obj->flags|=MOBY_NO_UPDATE;
            moby_set_state(obj,4,-1);
            return;
        }
        state->progress=0;
        state->ride.flags|=1;
        vec_copy(state->start_position, obj->position);
        vec_copy(state->start_rotation, obj->rot);
        if (g_level_checkpoint_l18.mobys.gone[state->linked_moby] ||
            ((*(&obj->mission)) != MISSION_NONE && (*(&state->unk_92)) && (g_saved_mission_flags[(*(&obj->mission))+g_current_map_index*16]&128)) ||
            (state->region!=-1 && coll_point_inside_region(g_hero.motion.pos,state->region))) {
            qcopy_nc(obj->position,g_cuboids_l18[state->target_cuboid].position);
            qcopy_nc(obj->rot,g_cuboids_l18[state->target_cuboid].rotation);
            obj->flags|=MOBY_NO_UPDATE;
            if (!(*(&state->unk_91))) { DeleteMoby(obj); return; }
            moby_set_state(obj,3,-1);
        } else moby_set_state(obj,1,-1);
        break;
    case 1:
        if (!(*(&obj->command)) && !moby_is_switched_on(obj) && state->linked_moby!=-1 &&
            (*&g_moby_pool_start_l18[state->linked_moby].state)!=254 &&
            (*&g_moby_pool_start_l18[state->linked_moby].state)!=253 &&
            !((*(&obj->mission)) != MISSION_NONE && (*(&state->unk_92)) && (g_saved_mission_flags[(*(&obj->mission))+g_current_map_index*16]&128)) &&
            (state->region==-1 || !coll_point_inside_region(g_hero.motion.pos,state->region))) goto effects;
        if (state->linked_moby_2!=-1) (*&g_moby_pool_start_l18[state->linked_moby_2].command)=1;
        if ((*(&state->unk_93))) mission_set_done((*(&obj->mission)));
        moby_set_state(obj,2,-1);
    effects:
        if (!(*(&state->unk_91)) && moby_get_hit(obj,0x40000,0)) {
            if (state->linked_moby_2!=-1) (*&g_moby_pool_start_l18[state->linked_moby_2].command)=1;
            FastVecAdd(delta,obj->rot_rows[1],obj->rot_rows[2]);
            vec_scale_to_length(delta,delta,1.0f/12.0f);
            FastVecAdd(offset,obj->position,obj->rot_rows[2]);
            SpawnExplosionEffects(obj, delta, offset, 0, 0, 10, 3, 16, 4, 2, 9, 1, -1, 15, 1, 1, -1, 0, 0x810001);
            part_spawn_masked_debris(obj, 31, delta, 3, 6, 3, 6, 255);
            obj->flags|=MOBY_HIDDEN;
            (*(&obj->in_view))=0;
            obj->collision=0;
            if (obj->oclass==MOBY_CLASS_TRIGGERED_MOVER) PlayMobySound(0,0,obj);
            if ((*(&state->unk_93))) mission_set_done((*(&obj->mission)));
            moby_set_state(obj,2,-1);
        }
        (*(&obj->hit_slot))=255;
        break;
    case 2:
        if (moby_enters_state(obj) && (obj->oclass==MOBY_CLASS_TRIGGERED_MOVE_TO_TARGET || obj->oclass==MOBY_CLASS_TRIGGERED_MOVE_TO_TARGET_2)) PlayMobySound(0,0,obj);
        state->progress+=1.0f/ state->move_frames;
        if (state->progress>1) state->progress=1;
        ease=1.0f-FastCos(state->progress*PI);
        ease*=0.5f;
        FastVecSub(delta,g_cuboids_l18[state->target_cuboid].position,state->start_position);
        FastVecScale(delta,delta,ease);
        FastVecAdd(obj->position,state->start_position,delta);
        (((Word *)(&obj->rot[2]))->f)=math_move_angle_toward_target(state->start_rotation[2],g_cuboids_l18[state->target_cuboid].rotation[2],ease);
        (((Word *)(&obj->rot[1]))->f)=math_move_angle_toward_target(state->start_rotation[1],g_cuboids_l18[state->target_cuboid].rotation[1],ease);
        (((Word *)obj->rot)->f)=math_move_angle_toward_target(state->start_rotation[0],g_cuboids_l18[state->target_cuboid].rotation[0],ease);
        if (state->progress>=1) moby_set_state(obj,3,-1);
        break;
    case 3:
        if (state->linked_moby_2!=-1 && (*&g_moby_pool_start_l18[state->linked_moby_2].command)) break;
        if ((*(&state->unk_90))) { g_camera_l18.in_water=0; hero_detach_from_object_jp(0); }
        obj->flags|=MOBY_NO_UPDATE;
        break;
    }
    if ((*(&obj->state))<3) {
        FastVecSub(delta,obj->position,oldpos);
        moby_ride_from_poses(&state->ride,delta,oldrot,obj->rot);
    }
}
