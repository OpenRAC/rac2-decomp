#include "include_asm.h"

#include "common.h"
#include "structs/hero.h"
extern int g_trace_current_game_mode[] __attribute__((sda));
typedef struct { char pad[0x1C]; int count; float point[4]; char rest[0x20]; } CollisionE5;
extern CollisionE5 g_trace_collision_hit;
extern int g_current_map_index;
extern float *g_trace_surface_height_ptr;
extern float g_trace_camera_eye_state[];
extern int part_alloc_effect_slot(void *, void *, float, float, float);
extern void part_steer_effect_direction(int, float *, int);
extern void vec_add_object_direction_scaled(void *, float *, float);
extern int CollLine(void *, void *, int, void *, int);
extern int GetCollHitMaterial(void);
extern int fast_dec_word_timer(int *);
extern void FastVecAdd(float *, float *, float *);
extern void FastVecSub(float *, float *, float *);
extern void FastVecScale(float *, float *, float);
extern void vec_scale_to_length(float *, float *, float);
extern void table_clear_entry_flag(int);

/* Flies a small test effect from the start point along the motion direction until it hits something, then reports the hit spot, surface direction and what was hit. */
int coll_trace_projectile_to_impact_pal(float *start, float *motion, float *destination, float *normal,
                 void *owner, int *object_out, int *type_out, float scale)
{
    float current[4] __attribute__((aligned(16)));
    float step[4] __attribute__((aligned(16)));
    float previous[4] __attribute__((aligned(16)));
    struct { float header[4]; float last[4]; char rest[0xE0]; } effect __attribute__((aligned(16)));
    float adjustment[4] __attribute__((aligned(16)));
    int count;
    int result = 0;
    int slot, i, type;
    if (g_hero.state.current == HERO_STATE_STAND_STILL || g_trace_current_game_mode[0]) return 0;
    qcopy(effect.last, start);
    slot = part_alloc_effect_slot(&effect, 0, 1.0f, 1.0f, 1.0f);
    qcopy(previous, start);
    qcopy(current, start);
    qcopy(step, motion);
    count = 250;
    while (!fast_dec_word_timer(&count)) {
        qcopy(previous, current);
        for (i = 9; i >= 0; i--) {
            part_steer_effect_direction(slot, step, 0);
            FastVecAdd(current, current, step);
            qcopy(effect.last, current);
            vec_add_object_direction_scaled(current, step, scale);
        }
        if (CollLine(previous, current, 18, owner, 0)) {
            type = GetCollHitMaterial();
            if (g_trace_collision_hit.count > 0 || type != -1) {
                if (type_out) *type_out = type;
                qcopy(destination, g_trace_collision_hit.point);
                if (g_current_map_index == 1 && type == 3 && g_trace_surface_height_ptr) {
                    destination[2] = *g_trace_surface_height_ptr;
                    qcopy(adjustment, step);
                    adjustment[2] = 0;
                    vec_scale_to_length(adjustment, adjustment, -0.9f);
                    FastVecAdd(destination, adjustment, destination);
                }
                break;
            }
        }
    }
    if (count) {
        FastVecScale(normal, (float *)((char *)&g_trace_collision_hit + 0x40), 0.0009765625f);
        vec_scale_to_length(normal, normal, 1.0f);
        if (object_out) *object_out = *(int *)((char *)&g_trace_collision_hit + 0x18);
        result = 1;
        FastVecSub(previous, destination, g_trace_camera_eye_state);
        FastVecScale(previous, previous, 0.94f);
        FastVecAdd(destination, previous, g_trace_camera_eye_state);
    }
    table_clear_entry_flag(slot);
    return result;
}
