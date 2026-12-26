#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct HomingFollowerVars {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ f32 unk_30[4];
    /* 0x40 */ u8 pad_40[0x1C];
    /* 0x5C */ u32 unk_5C;
    /* 0x60 */ u8 pad_60[0x80];
    /* 0xE0 */ s32 unk_E0;
} HomingFollowerVars;

extern int g_hero_l12_control_mode __attribute__((nosda));

extern int g_level_render_word __attribute__((nosda));

extern char *g_level_pointer_unused __attribute__((sda));

/* Clear the two flag bits on every object of the chain while a mode gate holds.
   Near miss: nonmatching/levels/func_L12_00388038.c */

extern int g_current_map_index;

extern void *tv_screen_find_nearest(float, float, float);

extern void matrix_mul_vec3(void *, void *, void *);

extern void FastVecScale(void *, void *, float);

extern void FastVecAdd(void *, void *, void *);

extern char g_trail_slice_mesh[];

extern int g_trail_slice_source __attribute__((sda));

typedef struct {
    char pad0[0x30];
    unsigned int mode;
    int count;
    char pad1[0x18];
    int mesh;
    char pad2[0x138];
    int *entries[4];
} State;

extern State g_trail_slice_state;

/* Builds the level's four trail slices for the mesh its state points at. */
void todano_build_trail_slice_meshes(void)
{
    int index;
    Moby *obj;
    float scale;
    char *srcRow;
    int i;
    int rowOffset;

    if (g_current_map_index != 12)
        return;

    obj = 0;
    index = -1;
    if (g_trail_slice_state.mode < 2) {
        obj = tv_screen_find_nearest(0.0f, 0.0f, 0.0f);
        index = 2;
    }
    if (index != -1 && obj != 0) {
        if (g_trail_slice_state.entries[index] != 0) {
            char *objPos = obj->position;
            char *objRot = obj->rot_rows;
            g_trail_slice_state.mesh = (int)g_trail_slice_mesh;
            srcRow = (char *)&g_trail_slice_source;
            rowOffset = 0x20;
            i = 3;
            scale = obj->scale / *(float *)((int)((u8 *)obj->pclass) + 0x24);
            for (; i >= 0; i--) {
                matrix_mul_vec3((char *)(g_trail_slice_state.mesh + rowOffset), srcRow, objRot);
                FastVecScale((char *)(g_trail_slice_state.mesh + rowOffset),
                              (char *)(g_trail_slice_state.mesh + rowOffset), scale);
                FastVecAdd((char *)(g_trail_slice_state.mesh + rowOffset),
                              (char *)(g_trail_slice_state.mesh + rowOffset), objPos);
                rowOffset += 0x10;
                srcRow += 0x10;
            }
            *(int *)(g_trail_slice_state.mesh + 0x68) = g_trail_slice_state.entries[index];
        }
    }
    if (g_trail_slice_state.mode == 0 && g_trail_slice_state.count >= 0x925)
        g_trail_slice_state.mesh = 0;
    if (g_trail_slice_state.mode == 1 && g_trail_slice_state.count < 0x3C)
        g_trail_slice_state.mesh = 0;
}

typedef int Quadword __attribute__((mode(TI)));

extern float FastVecDot(void *, void *);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void moby_set_state(void *, int, int);
extern int moby_transform_point_and_rotation_by_parent(void *, void *, void *, void *, void *, void *);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern int moby_is_state_two(char *);
extern char *g_homing_follower_check_moby_base __attribute__((sda));
extern char *g_homing_follower_parent_moby_base;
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
        state->unk_5C |= 4;
        object->parts_left = 3;
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (state->unk_E0 == -1 ||
            moby_is_state_two(g_homing_follower_check_moby_base + (state->unk_E0 << 8)) == 0) {
            vec_scale_to_length(state->unk_30, object->rot_rows[1], -(g_homing_follower_free_speed * 0.016666668f));
            object->anim_speed = g_homing_follower_free_side_speed;
        } else {
            moby_transform_point_and_rotation_by_parent(object, g_homing_follower_parent_moby_base + (state->unk_E0 << 8), object->position,
                          object->rot, targetOffset, sideDir);
            targetOffset[2] = 0.0f;
            FastVecSub(push, targetOffset, object->position);
            *(Quadword *)targetOffset = *(Quadword *)push;
            targetOffset[2] = 0.0f;
            sideDir[0] = FastCos(object->rot[2] + 4.7123895f);
            sideDir[1] = FastSin(object->rot[2] + 4.7123895f);
            sideDir[2] = 0.0f;
            sideSpeed = FastVecDot(targetOffset, sideDir);
            push[0] = FastCos(object->rot[2]) * sideSpeed * 0.1f;
            push[1] = FastSin(object->rot[2]) * sideSpeed * 0.1f;
            push[2] = 0.0f;
            mat_combine_and_store((char *)state + 0x20, push, object->rot, object->rot);
            object->anim_speed = sideSpeed * 59.999996f;
        }
        spinCount = 6;
        while (--spinCount >= 0)
            ;
        break;
    }
}
