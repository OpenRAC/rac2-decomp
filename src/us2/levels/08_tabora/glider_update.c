#include "common.h"
#include "pvars/glider.h"
#include "pvars/thrown_object.h"
#include "structs/hero.h"
#include "structs/vector.h"


extern void DeleteMoby(void *);


extern f32 math_fabs(f32);
extern int FloatToInt(f32);


extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);


extern int FloatToInt(float);
extern char *part_spawn_trail(void *, void *, void *, int, int, int, int, int, int);
extern int func_001163B0(void);
extern float FastAddRotations(float, float);


/* func_L08_003D8348 is defined in L08_003D8348-init.c. */

/* the entry's sound handle and both of the moby's own handles are released */
/* func_L08_003D8AB0 uses -fno-gcse in L08_003D8AB0.c. */

/* func_L08_003D8CA8 is matched in its own unit, src/levels/08_tabora/crawler_choose_goal.c (-g). */

extern float math_random_float_range(float, float);
extern float math_fabs(float);

/* the countdown runs while the entry is flagged, then the timer field saturates */
extern float coll_probe_ground_height_below(void *, int, float);
/* EE ABI interleaving of (f32 *, f32 *, s32, f32, f32, f32, f32): each bank keeps its order. */
extern void matrix_mul_vec3(void *, void *, void *);

/* func_L08_003D9F68 is defined in L08_003D9F68-g8.c. */

/* func_L08_003F6D30 is defined in L08_003F6D30-g8.c. */

/* func_L08_003F6E18 is defined in L08_003F6E18-g8.c. */


/* 128-bit copies reach lq/sq only through TImode. */

/* func_L08_003F79E0 is defined in L08_003F79E0-qcopy-barrier.c. */

extern void moby_set_state(void *, s32, s32);
extern u8 g_inventory_have_flags[] __attribute__((sda));
extern u8 g_request_l08_queue[];
extern s32 g_cutscene_l08_active_flag[] __attribute__((sda));
extern s32 g_glider_flag_table[] __attribute__((sda));
extern u8 *g_collision_box_table[] __attribute__((sda));
extern s32 IsPointInCuboid(void *, s32);
extern s32 req_push_queue(void *, s32);
extern s32 req_launch_queued(void *);
extern void part_spawn_sparkles_and_glow_rings(u8 *);
extern s32 game_is_either_mode_two(void);
extern void hero_reset_position_and_direction(u8 *, u8 *, s32, s32);
extern void help_unlock_entry(s32);
extern void value_set_entry_by_index_us2(s32, s32);
extern int MemcardSave(s32, s32);

/* Updates the Glider moby (class 3675): it rises into place, turns slowly, and when the hero is near it plays a sound and removes itself. */
void glider_update_us2(u8 *self) {
    GliderVars *vars = *(u8 **)(self + 0x68);
    u8 *entry;

    switch (self[0x20]) {
    case 0:
        if (g_inventory_have_flags[13] != 0) {
            DeleteMoby(self);
            break;
        }
        *(float *)(self + 0x18) = *(float *)(self + 0x18) + 0.75f;
        *(float *)(self + 0x2C) = *(float *)(*(u8 **)(self + 0x24) + 0x24) * 1.5f;
        moby_set_state(self, 1, -1);
        break;
    case 1:
        *(float *)(self + 0xF8) = FastAddRotations(*(float *)(self + 0xF8), 0.07853982597589493f);
        if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index) != 0) {
            if (req_push_queue(g_request_l08_queue, 0x5B) != 0) {
                req_launch_queued(g_request_l08_queue);
                self[0x20] = 2;
            }
        }
        if (self[0x31] != 0)
            part_spawn_sparkles_and_glow_rings(self);
        break;
    case 2:
        g_glider_flag_table[10] = 1;
        if (g_cutscene_l08_active_flag[0] == 2) {
            self[0x31] = 0;
            *(u16 *)(self + 0x34) |= 1;
        }
        if (game_is_either_mode_two() != 0)
            break;
        g_glider_flag_table[10] = 0;
        self[0x31] = 1;
        entry = g_collision_box_table[0];
        *(u16 *)(self + 0x34) &= 0xFFFE;
        entry += vars->cuboid * 0x80;
        hero_reset_position_and_direction(entry + 0x30, entry + 0x70, 0, 1);
        help_unlock_entry(0x15);
        value_set_entry_by_index_us2(0x122B, -1);
        MemcardSave(0, -1);
        DeleteMoby(self);
        break;
    }
}

/* func_L08_0040F9D0 is matched in its own unit, src/levels/shared/moby/groups/moby_spawn_spinning_object.c (-frac2-qcopy -frac2-qcopy-barrier). */

extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern int FloatToInt(float);
extern char *part_spawn_trail(void *, void *, void *, int, int, int, int, int, int);
extern int func_001163B0(void);
extern float FastCos(float);
extern float FastSin(float);
extern void FastVecAdd(void *, void *, void *);

extern f32 FastCos(f32);
extern f32 FastSin(f32);
extern void FastVecAdd(void *, void *, void *);

/* five rounds: each picks a direction, two spreads and a life time */
/* the entry's own two handles and its sound handle are released */
/* the queued sound of the entry is released and the flag cleared */
extern float coll_probe_ground_height_below(void *, int, float);

/* the swing angle is folded into the moby's frame and the subobject is ticked */
/* func_L08_00423010 is in its own unit. */

/* func_L08_004233E0 is defined in L08_004233E0-init.c. */

/* func_L08_004237F0 is matched in its own unit, src/levels/08_tabora/sandfly_tick_timers.c (default flags). */

/* the driver is primed, the entry follows its mount and then its own update runs */
