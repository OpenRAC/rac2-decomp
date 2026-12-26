#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/gameplay.h"
#include "game/render.h"

#include "structs/weapon_row.h"
#include "structs/hero.h"
typedef float VecE[4] __attribute__((aligned(16)));
extern VecE g_coll_hit_point, g_coll_hit_position;
extern s32 g_item_ammo_counts[];
extern s32 g_game_time[] __attribute__((sda));
extern s32 g_ammo_pickup_time[] __attribute__((sda));
extern s32 D_001B24A8_gp SDATA(g_ammo_pickup_time);
extern void value_forward_three_args_us2(s32, s32, s32);
