#include "common.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/math.h"

extern u32 g_emitter_pair_table;
extern f32 g_timer_tick_step __attribute__((sda));
extern u8 *g_moby_record_base __attribute__((sda));
s32 route_check_points(u32 moby, u8 *first, u8 *second);
extern s32 FindRouteNodeIndex(u32, f32 *);
extern u32 g_path_puzzle_adjacency;
extern s32 ref_L03_003E3750_00(u8 *, u32);
extern s32 g_activeGadgetItem;
extern f32 g_gadget_scale;
extern f32 g_gadget_approach_value __attribute__((sda));
extern u32 path_build_region_link_graph(u8 *, u8 *, u8 *, s32);
extern s32 path_find_route_node_containing_point(u8 *, u8 *, s32, s32 *);
s32 route_check_object_points(u8 *, u8 *, u8 *);
extern f32 g_effect_aim_offset_scale;

/* Updates the Blue Swingshot Target. Once active, it turns two of its rotation values toward their goals. (PAL: 50 Hz turn rates) */
void blue_swingshot_target_update_pal(Moby *moby) {
    if (moby->in_view == 0)
        return;
    moby->rot[1] = FastAddRotations(moby->rot[1],
                                        0.12566373f);
    moby->rot[2] = FastAddRotations(moby->rot[2],
                                        0.055850547f);
}


