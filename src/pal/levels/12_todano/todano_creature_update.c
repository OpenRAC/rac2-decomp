#include "common.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"

#include "structs/moby.h"
#include "pvars/space_tourist.h"
extern float g_creature_float_param __attribute__((sda));
extern int g_tourist_wait_counter __attribute__((sda));
extern Cuboid *g_cuboids_l12[] __attribute__((sda));
extern CameraSystem g_camera_l12;
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern void gfx_add_two_glow_sprites(u8 *);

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
        qcopy(vars->start_position, moby->position);
        FastVecSub(vars->seat_offset, moby->position, g_cuboids_l12[0][vars->unk_518].position);
        matrix_mul_vec3(vars->seat_offset, vars->seat_offset, g_cuboids_l12[0][vars->unk_518].inverse[0]);
        vars->move.body_turns[0] = &vars->joint1_turn;
        vars->move.body_turns[1] = &vars->joint0_turn;
        vars->route_end = path_build_route_nodes(moby, vars->unk_510, vars->route_nodes, 32);
        moby->collision = 0;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        moby_set_state(moby, TOURIST_IS_GONE, 0);
        if (moby->next_seq)anim_start_blended_pal(moby, 0, 0, 0);
        g_tourist_wait_counter = 0;
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_camera_l12.pos) < 24) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    moby_apply_damage_to_object_pal(moby, &vars->reaction, 0);
    if (moby->state != TOURIST_EXPLODES && moby->state != TOURIST_IS_GONE)gfx_add_draw_callback_third(gfx_add_two_glow_sprites, moby);
}
