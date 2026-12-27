#include "common.h"
#include "globals/scene_playback_state.h"
#include "units.h"
#include "enums/level.h"
#include "pvars/homing_follower.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/ui.h"

/* Clear the two flag bits on every object of the chain while a mode gate holds.
   Near miss: nonmatching/levels/func_L12_00388038.c */

extern int g_current_map_index;

extern char g_trail_slice_mesh[];

extern int g_trail_slice_source __attribute__((sda));

extern ScenePlaybackState g_scene_playback_state_l12;

/* Builds the level's four trail slices for the mesh its state points at. */
void todano_build_trail_slice_meshes(void)
{
    int index;
    Moby *obj;
    float scale;
    char *srcRow;
    int i;
    int rowOffset;

    if (g_current_map_index != LEVEL_TODANO)
        return;

    obj = 0;
    index = -1;
    if ((unsigned int)g_scene_playback_state_l12.selected < 2) {
        obj = tv_screen_find_nearest(0.0f, 0.0f, 0.0f);
        index = 2;
    }
    if (index != -1 && obj != 0) {
        if ((int *)g_scene_playback_state_l12.objects[index] != 0) {
            char *objPos = obj->position;
            char *objRot = obj->rot_rows;
            *(int *)&g_scene_playback_state_l12.capture = (int)g_trail_slice_mesh;
            srcRow = (char *)&g_trail_slice_source;
            rowOffset = 0x20;
            i = 3;
            scale = obj->scale / obj->pclass->scale;
            for (; i >= 0; i--) {
                matrix_mul_vec3((char *)((int)g_scene_playback_state_l12.capture + rowOffset), srcRow, objRot);
                FastVecScale((char *)((int)g_scene_playback_state_l12.capture + rowOffset),
                              (char *)((int)g_scene_playback_state_l12.capture + rowOffset), scale);
                FastVecAdd((char *)((int)g_scene_playback_state_l12.capture + rowOffset),
                              (char *)((int)g_scene_playback_state_l12.capture + rowOffset), objPos);
                rowOffset += 0x10;
                srcRow += 0x10;
            }
            *(int *)((int)g_scene_playback_state_l12.capture + 0x68) = (int *)g_scene_playback_state_l12.objects[index];
        }
    }
    if ((unsigned int)g_scene_playback_state_l12.selected == 0 && g_scene_playback_state_l12.frame >= 0x925)
        *(int *)&g_scene_playback_state_l12.capture = 0;
    if ((unsigned int)g_scene_playback_state_l12.selected == 1 && g_scene_playback_state_l12.frame < 0x3C)
        *(int *)&g_scene_playback_state_l12.capture = 0;
}

extern Moby *g_homing_follower_check_moby_base __attribute__((sda));
extern Moby *g_homing_follower_parent_moby_base;
extern float g_homing_follower_free_speed __attribute__((sda));
extern float g_homing_follower_free_side_speed __attribute__((sda));

/* Moby class 4945 update. Per-state step of a homing object: state 0 starts it, state 1 steers it by the thing it
   follows (or just turns it) and then spins a short delay loop. */
void homing_follower_update(Moby *object) {
    HomingFollowerVars *state = object->pvars;
    float targetOffset[4];
    float sideDir[4];
    float push[4];
    float sideSpeed;
    int spinCount;

    switch (object->state) {
    case 0:
        state->ride.flags |= 4;
        object->parts_left = 3;
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (state->parent_index == -1 ||
            moby_is_state_two(&g_homing_follower_check_moby_base[state->parent_index]) == 0) {
            vec_scale_to_length(state->ride.step, object->rot_rows[1], -(g_homing_follower_free_speed * PER_SEC(1)));
            object->anim_speed = g_homing_follower_free_side_speed;
        } else {
            moby_transform_point_and_rotation_by_parent(object, &g_homing_follower_parent_moby_base[state->parent_index], object->position,
                          object->rot, targetOffset, sideDir);
            targetOffset[2] = 0.0f;
            FastVecSub(push, targetOffset, object->position);
            vec_copy(targetOffset, push);
            targetOffset[2] = 0.0f;
            sideDir[0] = FastCos(object->rot[2] + DEG(270));
            sideDir[1] = FastSin(object->rot[2] + DEG(270));
            sideDir[2] = 0.0f;
            sideSpeed = FastVecDot(targetOffset, sideDir);
            push[0] = FastCos(object->rot[2]) * sideSpeed * 0.1f;
            push[1] = FastSin(object->rot[2]) * sideSpeed * 0.1f;
            push[2] = 0.0f;
            moby_ride_from_poses(&state->ride, push, object->rot, object->rot);
            object->anim_speed = sideSpeed * 59.999996f;
        }
        spinCount = 6;
        while (--spinCount >= 0)
            ;
        break;
    }
}
