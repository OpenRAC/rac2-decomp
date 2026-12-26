#include "common.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"

#include "structs/moby.h"
#include "pvars/space_tourist.h"
extern float g_creature_float_param __attribute__((sda));
extern int g_tourist_wait_counter __attribute__((sda));
extern u8 *g_path_waypoint_table[] __attribute__((sda));
extern u8 g_hero_prev_position[];
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void gfx_add_two_glow_sprites(u8 *);
typedef struct TodanoInitState {
    u8 pad0[0x28];
    u8 f28;
    u8 pad29[0x47];
    u8 f70;
    u8 f71;
    u8 f72;
    u8 pad73[0x3];
    u8 f76;
    u8 f77;
    u8 pad78[0x4];
    float f7C;
    float f80;
    float f84;
    float f88;
    float f8C;
    float f90;
    float f94;
    u8 pad98[0x4];
    float f9C;
    u8 padA0[0x8];
    int fA8;
    u8 padAC[0x20];
    u8 fCC;
    u8 fCD;
    u8 fCE;
    u8 fCF;
    u8 padD0[0x2];
    u8 fD2;
    u8 fD3;
    u8 padD4[0x43C];
    int f510;
    u8 pad514[0x4];
    int f518;
    u8 pad51C[0x34];
    float f550;
    float f554;
    float f558;
    float f55C;
    float f560;
    u8 pad564[0x18];
    float f57C;
    float f580;
    float f584;
    int f588;
    int f58C;
    u8 pad590[8];
    u8 *f598, *f59C;
    u8 pad5A0[0x1F0];
    int f790;
} TodanoInitState;

/* Updates a Todano creature: on the first frame sets up its movement tuning, path route and timers, then keeps it near the hero and draws its glow sprites. */
void todano_creature_update_pal(Moby *moby) {
    SpaceTouristVars *vars = moby->pvars;
    if (!moby->state) {
        int kind;
        moby->parts_left = 1 << math_random_int_below(6);
        kind = 3;
        vars->reaction.small_top_time = kind;
        vars->reaction.big_top_time = kind;
        vars->reaction.behavior = kind;
        vars->reaction.state = 9;
        vars->reaction.small_anim = 8;
        vars->reaction.big_anim = 8;
        vars->reaction.death_anim = 9;
        vars->reaction.tumble_anim = 10;
        vars->reaction.speed = 0.120000005f;
        vars->reaction.rise_speed = PAL_SPEED(PER_SEC(4));
        vars->reaction.gravity = 0.006f;
        vars->reaction.fall_gravity = 0.012f;
        vars->reaction.drag = 0.006f;
        vars->reaction.radius = 0.5f;
        vars->reaction.height = 0.5f;
        vars->reaction.bounce = 0.4f;
        vars->reaction.small_land_time = 6;
        vars->reaction.big_land_time = 6;
        vars->reaction.death_top_time = 13;
        vars->reaction.death_land_time = 26;
        vars->info.weight = kind;
        moby->update_dist = 200;
        moby->draw_dist = 200;
        vars->move.arrive_distance = 0.25f;
        vars->move.clearance = g_creature_float_param;
        vars->move.radius = 0.3f;
        vars->move.max_step_up = 1;
        vars->move.max_step_down = 1;
        vars->move.walk_angle = DEG_PER_SEC(900);
        vars->move.gravity = PAL_ACCEL(PER_SEC_SQ(20));
        vars->move.area_path = -1;
        vars->move.max_slope = 3.14159f;
        vars->move.flags |= 1;
        moby_set_controller_speed_limits(moby, PAL_ACCEL(0.0033333334f), 0.120000005f, PAL_ACCEL(DEG(0.2f)), PAL_SPEED(PER_SEC(DEG(720))));
        qcopy(vars->pad_760, moby->position);
        FastVecSub(vars->seat_offset, moby->position, g_path_waypoint_table[0] + (vars->unk_518 << 7) + 0x30);
        matrix_mul_vec3(vars->seat_offset, vars->seat_offset, g_path_waypoint_table[0] + (vars->unk_518 << 7) + 0x40);
        vars->move.body_turns[0] = &vars->joint1_turn;
        vars->move.body_turns[1] = &vars->joint0_turn;
        vars->route_end = path_build_route_nodes(moby, vars->unk_510, vars->route_nodes, 32);
        moby->collision = 0;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        moby_set_state(moby, 1, 0);
        if (moby->next_seq)anim_start_blended_pal(moby, 0, 0, 0);
        g_tourist_wait_counter = 0;
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_hero_prev_position) < 24) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    moby_apply_damage_to_object_pal(moby, &vars->reaction, 0);
    if (moby->state != 8 && moby->state != 1)gfx_add_draw_callback_third(gfx_add_two_glow_sprites, moby);
}
