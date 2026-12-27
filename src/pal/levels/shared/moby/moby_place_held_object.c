#include "common.h"
#include "structs/camera.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/gameplay.h"

extern void moby_set_state(u8 *, u8, s32);
extern void route_choose_target_point(u8 *, void *, f32 *);
extern void route_set_node_enabled_flag(u32, u8 *, s32);
extern void anim_start_blended_pal(void *, int, int, int);
extern void moby_set_flag_bit(u8 *entity, s32 enabled);
extern char g_hero_position[];
typedef struct {
    u8 pad0[0x110];
    f32 f110;
    f32 f114;
    u8 pad118[0x220 - 0x118];
    u32 f220;
    u8 pad224[0x340 - 0x224];
    f32 f340[4];
    u8 pad350[0x358 - 0x350];
    u8 *f358;
} L03_5EE8Vars;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
} L03_5EE8Class;
typedef struct {
    u8 pad0[0x24];
    L03_5EE8Class *f24;
    u8 pad28[0x43 - 0x28];
    u8 f43;
    u8 pad44[0x68 - 0x44];
    L03_5EE8Vars *f68;
    u8 pad6c[0x98 - 0x6C];
    s32 f98;
} L03_5EE8Moby;
s32 route_check_points(u32 a0, u8 *first, u8 *second);
s32 route_check_object_points(u8 *, u8 *, u8 *);

/* Finds a safe spot for the object this one is holding and puts it down there. If the spot is blocked, it keeps holding the object. */
void moby_place_held_object_pal(L03_5EE8Moby *moby) {
    f32 pos[4] __attribute__((aligned(16)));
    f32 test[4] __attribute__((aligned(16)));
    L03_5EE8Vars *vars = moby->f68;

    route_set_node_enabled_flag(vars->f220, vars->f358 + 0x10, 0);
    route_choose_target_point(vars->f358, g_hero_position, pos);
    qcopy(test, pos);
    test[2] += vars->f110 + vars->f114;
    if (coll_test_point(test, 0, moby, vars->f110) == 0) {
        qcopy(vars->f340, pos);
        moby_set_flag_bit(vars->f358, 0);
        vars->f358 = 0;
        moby->f98 = moby->f24->f10;
        moby_set_state((u8 *)moby, 0x11, 4);
        if (moby->f43 != 0) {
            anim_start_blended_pal(moby, 0, 0, 0x11);
        }
    } else {
        route_set_node_enabled_flag(vars->f220, vars->f358 + 0x10, 1);
    }
}
