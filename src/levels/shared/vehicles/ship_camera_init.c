#include "common.h"
#include "structs/explosion.h"
#include "structs/ship_flight.h"
#include "pvars/hero_ship.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "pvars/spinning_collectible.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/math.h"

/* The two small-data words below are reached through $gp in ordinary flow, not
   in a delay slot, so this unit has to be the -G8 sibling of stream_spawn_piece.c. */
extern int g_ship_state __attribute__((sda));

extern int g_ship_transition_timer __attribute__((sda));

/* Three per-slot tables indexed by the state's slot number. Each is an incomplete sda array:
   cc1 then keeps every table address as one `la`, which the assembler expands to an adjacent
   absolute lui/addiu pair, while g_limited_blast_count (sized) is reached through $gp. */
extern float g_expanding_effect_scales[] __attribute__((sda));
extern int g_expanding_effect_alphas[] __attribute__((sda));
extern int g_blast_slot_used[] __attribute__((sda));
extern float g_limited_blast_count __attribute__((sda));
extern CameraSystem g_camera_l05;
extern void DrawExpandingBillboardEffect(void *);

extern CameraDef *g_camera_defs_l05 MACRO_ADDR;
extern Moby *g_moby_pool_start_l05 MACRO_ADDR;
extern int g_current_map_index __attribute__((sda));
extern float g_ship_aim_distance __attribute__((sda));
extern float g_ship_aim_side_scale __attribute__((sda));
extern float g_ship_aim_up_scale __attribute__((sda));
extern float g_ship_side_offset __attribute__((sda));
extern float g_ship_up_offset_scale __attribute__((sda));
extern float g_ship_lean_down_scale __attribute__((sda));
extern float g_ship_bank_scale __attribute__((sda));
extern float g_ship_aim_spring_length __attribute__((sda));
extern float g_cam_second_b_x __attribute__((sda));
extern float g_cam_second_b_y __attribute__((sda));
extern float g_cam_second_b_z __attribute__((sda));
extern float g_cam_first_b_x __attribute__((sda));
extern float g_cam_first_b_y __attribute__((sda));
extern float g_cam_first_b_z __attribute__((sda));
extern float g_cam_first_a_x __attribute__((sda));
extern float g_cam_first_a_y __attribute__((sda));
extern float g_cam_first_a_z __attribute__((sda));
extern float g_ship_race_pitch_limit __attribute__((sda));
extern float g_ship_race_yaw_limit __attribute__((sda));
extern float g_cam_third_b_y __attribute__((sda));
extern float g_cam_third_b_x __attribute__((sda));
extern float g_cam_third_b_z __attribute__((sda));
extern float g_cam_third_a_x __attribute__((sda));
extern float g_cam_third_a_y __attribute__((sda));
extern float g_cam_third_a_z __attribute__((sda));
extern float g_cam_third_c __attribute__((sda));
extern float g_cam_third_d __attribute__((sda));
extern float g_cam_second_look_a_x __attribute__((sda));
extern float g_cam_second_look_a_y __attribute__((sda));
extern float g_cam_second_look_a_z __attribute__((sda));
extern float g_cam_second_look_b_y __attribute__((sda));
extern float g_cam_second_look_b_z __attribute__((sda));
extern float g_cam_second_look_b_x __attribute__((sda));
extern float g_cam_second_look_d __attribute__((sda));
extern float g_ship_pitch_stiffness __attribute__((sda));
extern float g_ship_pitch_damping __attribute__((sda));
extern float g_ship_pitch_max_step __attribute__((sda));
extern float g_ship_yaw_stiffness __attribute__((sda));
extern float g_ship_yaw_damping __attribute__((sda));
extern float g_ship_yaw_max_step __attribute__((sda));
extern float g_ship_pitch_limit __attribute__((sda));
extern float g_ship_yaw_limit __attribute__((sda));

/* Reports 1 while the second word is set; otherwise whether the first word,
   minus two, is below two as an unsigned value. */
int ship_is_after_scene(void)
{
    if (g_ship_transition_timer != 0)
        return 1;
    return (unsigned int)(g_ship_state - 2) < 2;
}

/* On the first pass seeds the slot's speed and timer, then picks the state's +0x40 rate from
   the distance to g_camera_eye_l05; afterwards either chains DrawExpandingBillboardEffect or releases the
   slot and drops the live count. */
void expanding_effect_update(Moby *object)
{
    ExplosionVars *state = object->pvars;

    if (!object->state) {
        g_expanding_effect_scales[state->owner_or_slot] = 0.01f;
        g_expanding_effect_alphas[state->owner_or_slot] = 0x80;
        object->state = 1;
        if (fast_vec_dist(object->position, g_camera_l05.pos) > 200.0f)
            state->size = 4.0f;
        else if (fast_vec_dist(object->position, g_camera_l05.pos) > 100.0f)
            state->size = 2.0f;
        else if (fast_vec_dist(object->position, g_camera_l05.pos) > 25.0f)
            state->size = 1.0f;
        else if (fast_vec_dist(object->position, g_camera_l05.pos) > 0.0f)
            state->size = 0.5f;
    }
    if (!FastDecTimer(state)) {
        FastDecTimer(&state->flash_frames);
        gfx_add_draw_callback_second(DrawExpandingBillboardEffect, object);
    } else {
        g_blast_slot_used[state->owner_or_slot] = 0;
        g_limited_blast_count -= 1.0f;
        DeleteMoby(object);
    }
}

/* Loads the default look, then one of three parameter sets: the first when
   space_is_race reports set (its middle vector depends on g_current_map_index == LEVEL_GORN), the
   second (which also overrides the look) when g_current_map_index is 15, the third otherwise. The
   struct field stores let the scheduler hoist the global loads past them as retail does. */
void ship_load_settings(Camera *object)
{
    ShipCamState *record = object->state_buf;
    ShipSteering *steering = &record->steering;
    ShipCameraInfo *entry = g_camera_defs_l05[object->def_index].info;
    Moby *ship_moby = g_moby_pool_start_l05;
    HeroShipVars *ship = (ship_moby += entry->ship_moby)->pvars;

    ship->aim_distance = g_ship_aim_distance;
    ship->aim_side_scale = g_ship_aim_side_scale;
    ship->aim_up_scale = g_ship_aim_up_scale;
    ship->side_offset = g_ship_side_offset;
    ship->up_offset = g_ship_up_offset_scale;
    ship->lean_down_scale = g_ship_lean_down_scale;
    ship->bank_scale = g_ship_bank_scale;
    ship->aim_spring_length = g_ship_aim_spring_length;
    if (space_is_race()) {
        if (g_current_map_index == LEVEL_GORN) {
            steering->pitch_spring[0] = g_cam_second_b_x;
            steering->pitch_spring[1] = g_cam_second_b_y;
            steering->pitch_spring[2] = g_cam_second_b_z;
        } else {
            steering->pitch_spring[0] = g_cam_first_b_x;
            steering->pitch_spring[1] = g_cam_first_b_y;
            steering->pitch_spring[2] = g_cam_first_b_z;
        }
        steering->yaw_spring[0] = g_cam_first_a_x;
        steering->yaw_spring[1] = g_cam_first_a_y;
        steering->yaw_spring[2] = g_cam_first_a_z;
        steering->limits[1] = g_ship_race_pitch_limit;
        steering->limits[2] = g_ship_race_yaw_limit;
    } else if (g_current_map_index == LEVEL_GORN) {
        steering->pitch_spring[0] = g_cam_third_b_x;
        steering->pitch_spring[1] = g_cam_third_b_y;
        steering->pitch_spring[2] = g_cam_third_b_z;
        record->steering.yaw_spring[0] = g_cam_third_a_x;
        steering->yaw_spring[1] = g_cam_third_a_y;
        steering->yaw_spring[2] = g_cam_third_a_z;
        steering->limits[1] = g_cam_third_c;
        steering->limits[2] = g_cam_third_d;
        ship->aim_distance = g_cam_second_look_a_x;
        ship->aim_side_scale = g_cam_second_look_a_y;
        ship->aim_up_scale = g_cam_second_look_a_z;
        ship->side_offset = g_cam_second_look_b_y;
        ship->up_offset = g_cam_second_look_b_z;
        ship->lean_down_scale = g_cam_second_look_b_x;
        ship->bank_scale = g_ship_bank_scale;
        ship->aim_spring_length = g_cam_second_look_d;
    } else {
        steering->pitch_spring[0] = g_ship_pitch_stiffness;
        steering->pitch_spring[1] = g_ship_pitch_damping;
        steering->pitch_spring[2] = g_ship_pitch_max_step;
        record->steering.yaw_spring[0] = g_ship_yaw_stiffness;
        steering->yaw_spring[1] = g_ship_yaw_damping;
        steering->yaw_spring[2] = g_ship_yaw_max_step;
        steering->limits[1] = g_ship_pitch_limit;
        steering->limits[2] = g_ship_yaw_limit;
    }
}

/* A moby in the level's list, linked through +0x28 and tagged by the class id at +0xAA. */
extern u8 g_platinum_bolts[] MACRO_ADDR;
extern int g_current_map_index_word;
extern float g_collectible_spin_x __attribute__((sda));
extern float g_collectible_spin_y __attribute__((sda));
extern float g_collectible_spin_z __attribute__((sda));
extern Moby *g_pickup_first_moby __attribute__((sda));
extern Moby *g_moby_list_head_l05;

/* Creates a collectible of class 0x126C at a position, unless that one has already been collected. */
char *pickup_spawn_if_not_taken(float *position, u32 kind, s32 a2, s32 a3)
{
    Moby *moby;
    SpinningCollectibleVars *vars;
    Moby *listed;
    u8 *collected = g_platinum_bolts;

    if (kind >= 4 || collected[kind + (g_current_map_index_word << 2)] != 0)
        return 0;
    moby = CreateMoby(MOBY_CLASS_SPINNING_COLLECTIBLE);
    if (moby != 0) {
        float x, y, z, random_angle;

        vars = moby->pvars;
        moby->light = g_hero.moby->light;
        qcopy(moby->position, position);
        moby->draw_dist = 0x40;
        moby->update_dist = 0x40;
        moby->in_view = 1;
        vars->flag_index = kind;
        qcopy(vars->base_position, moby->position);
        vars->base_position[3] = moby->rot[2];
        moby->rot[0] = math_random_angle();
        moby->rot[1] = math_random_angle();
        moby->rot[2] = math_random_angle();
        random_angle = math_random_angle();
        x = g_collectible_spin_x;
        y = g_collectible_spin_y;
        z = g_collectible_spin_z;
        moby->rot[3] = random_angle;
        vars->unk_08 = a3;
        vars->unk_04 = a2;
        x *= DEG_PER_SEC(1);
        y *= DEG_PER_SEC(1);
        z *= DEG_PER_SEC(1);
        vars->spin_z = z;
        vars->spin_x = x;
        vars->spin_y = y;
        moby->state = 1;
        moby_init_randomized_vars(moby);
        set_moby_color(moby, 0x82, 0x82, 0x82);
        if (g_pickup_first_moby == 0) {
            for (listed = g_moby_list_head_l05; listed != 0; listed = listed->next) {
                if (listed->oclass == MOBY_CLASS_EQUIPMENT_HOLDER)
                    g_pickup_first_moby = listed;
            }
        }
    }
    return moby;
}

extern float g_cam_init_pos_x __attribute__((sda));
extern float g_cam_init_pos_y __attribute__((sda));
extern float g_cam_init_pos_z __attribute__((sda));
extern float g_ship_speed __attribute__((sda));
extern int g_ship_horizontal_input_ramp __attribute__((sda));
extern int g_ship_vertical_input_ramp __attribute__((sda));
extern void cam_load_entry_vectors(void *a0);
extern void space_explosion_clear_slots(void);
extern void ship_save_settings(void);

/* Sets up the starting state of the level's camera object: default position, blocks and rates. */
void ship_camera_init(Camera *object)
{
    ShipCamState *state;
    ShipCamState *state2;
    ShipSteering *steering;
    ShipRoll *roll;
    ShipCameraInfo *info;
    HeroShipVars *vars;
    CameraDef *defs;
    Moby *mobys;
    float rate;

    state = object->state_buf;
    state->start_pos[0] = g_cam_init_pos_x;
    state->start_pos[1] = g_cam_init_pos_y;
    state->start_pos[2] = g_cam_init_pos_z;
    vec_clear_128(state->unk_10);
    state->climb = 0;
    state->climb_speed = 0;

    state2 = object->state_buf;
    steering = &state2->steering;
    steering->yaw_spring[0] = g_ship_yaw_stiffness;
    steering->yaw_spring[1] = g_ship_yaw_damping;
    steering->yaw_spring[2] = g_ship_yaw_max_step;
    steering->limits[1] = g_ship_pitch_limit;
    steering->limits[2] = g_ship_yaw_limit;
    steering->pitch_spring[0] = g_ship_pitch_stiffness;
    steering->pitch_spring[1] = g_ship_pitch_damping;
    steering->pitch_spring[2] = g_ship_pitch_max_step;
    steering->limits[0] = 0;
    steering->turn_frames = 0;
    steering->unk_18 = 0;
    steering->turn_angle = 0;
    steering->turn_mode = SHIP_TURN_NONE;
    steering->unk_1F = 0;
    vec_clear_128(state2->steering.speeds);
    vec_clear_128(state2->steering.angles);
    cam_load_entry_vectors(object);
    gfx_set_clamped_view_distance(4096.0f);

    defs = g_camera_defs_l05;
    mobys = g_moby_pool_start_l05;
    roll = &((ShipCamState *)object->state_buf)->roll;
    roll->frames = 0;
    roll->delay = 0;
    roll->warp_delay = 0;
    roll->direction = 0;
    rate = g_ship_speed * PER_SEC(1);
    info = defs[object->def_index].info;
    info->hit_timer = 0;
    mobys += info->ship_moby;
    vars = mobys->pvars;
    vars->speed = rate;
    vars->rumble = -1;
    object->transition_state = CAMERA_TRANSITION_NONE;
    g_ship_state = SHIP_FLIES;
    space_explosion_clear_slots();
    g_ship_horizontal_input_ramp = 0;
    g_ship_vertical_input_ramp = 0;
    ship_save_settings();
}

extern float g_stream_ring_radius_a __attribute__((sda));
extern float g_stream_ring_radius_b __attribute__((sda));
extern float g_stream_span_a __attribute__((sda));
extern float g_stream_span_b __attribute__((sda));
extern float g_stream_layer_width_a __attribute__((sda));
extern float g_stream_layer_length_a __attribute__((sda));
extern float g_stream_layer_width_b __attribute__((sda));
extern float g_stream_layer_length_b __attribute__((sda));
extern float g_stream_layer_width_c __attribute__((sda));
extern float g_stream_layer_length_c __attribute__((sda));
extern float g_stream_layer_width_d __attribute__((sda));
extern float g_stream_layer_length_d __attribute__((sda));
extern float g_stream_scroll_u_a __attribute__((sda));
extern float g_stream_scroll_u_speed __attribute__((sda));
extern float g_stream_scroll_v_a __attribute__((sda));
extern float g_stream_scroll_v_speed __attribute__((sda));
extern float g_stream_scroll_w_a __attribute__((sda));
extern float g_stream_scroll_w_speed __attribute__((sda));
extern float g_stream_scroll_x_a __attribute__((sda));
extern float g_stream_scroll_x_speed __attribute__((sda));
extern float g_stream_scroll_y_a __attribute__((sda));
extern float g_stream_scroll_y_speed __attribute__((sda));
extern int g_stream_layer_param_a __attribute__((sda));
extern int g_stream_layer_param_b __attribute__((sda));
extern int g_stream_layer_param_c __attribute__((sda));
extern int g_stream_layer_param_d __attribute__((sda));
extern int g_stream_strip_texture_a __attribute__((sda));
extern int g_stream_strip_texture_b __attribute__((sda));
extern int g_stream_strip_texture_c __attribute__((sda));
extern int g_stream_strip_texture_d __attribute__((sda));
extern void gfx_draw_tiled_ground_quad(void *);
extern void gfx_build_textured_ring_strip(void *, void *, float, float, int, int,
                           float, float, float, float);

/* Advances five wrapped phases, then draws four layers along the actor heading. */
void gfx_draw_scrolling_stream_layers(Moby *actor)
{
    float direction[4] __attribute__((aligned(16)));
    g_stream_scroll_u_a += g_stream_scroll_u_speed;
    if (g_stream_scroll_u_a > 7.0f) g_stream_scroll_u_a -= 7.0f;
    else if (g_stream_scroll_u_a < -7.0f) g_stream_scroll_u_a += 7.0f;
    g_stream_scroll_v_a += g_stream_scroll_v_speed;
    if (g_stream_scroll_v_a > 7.0f) g_stream_scroll_v_a -= 7.0f;
    else if (g_stream_scroll_v_a < -7.0f) g_stream_scroll_v_a += 7.0f;
    g_stream_scroll_w_a += g_stream_scroll_w_speed;
    if (g_stream_scroll_w_a > 7.0f) g_stream_scroll_w_a -= 7.0f;
    else if (g_stream_scroll_w_a < -7.0f) g_stream_scroll_w_a += 7.0f;
    g_stream_scroll_x_a += g_stream_scroll_x_speed;
    if (g_stream_scroll_x_a > 7.0f) g_stream_scroll_x_a -= 7.0f;
    else if (g_stream_scroll_x_a < -7.0f) g_stream_scroll_x_a += 7.0f;
    g_stream_scroll_y_a += g_stream_scroll_y_speed;
    if (g_stream_scroll_y_a > 7.0f) g_stream_scroll_y_a -= 7.0f;
    else if (g_stream_scroll_y_a < -7.0f) g_stream_scroll_y_a += 7.0f;
    direction[0] = FastCos(actor->rot[2]);
    direction[1] = FastSin(actor->rot[2]);
    direction[2] = 0.0f;
    gfx_draw_tiled_ground_quad(actor);
    gfx_build_textured_ring_strip(actor->position, direction, g_stream_span_b, g_stream_ring_radius_b, g_stream_strip_texture_b, g_stream_layer_param_b,
                     g_stream_layer_length_d * 0.032258064f,
                     g_stream_layer_width_d * 0.2f, 0.0f, g_stream_scroll_u_a);
    gfx_build_textured_ring_strip(actor->position, direction, g_stream_span_a, g_stream_ring_radius_a, g_stream_strip_texture_a, g_stream_layer_param_a,
                     g_stream_layer_length_a * 0.032258064f,
                     g_stream_layer_width_a * 0.2f, g_stream_scroll_w_a, g_stream_scroll_u_a);
    gfx_build_textured_ring_strip(actor->position, direction, g_stream_span_a, g_stream_ring_radius_a, g_stream_strip_texture_d, g_stream_layer_param_d,
                     g_stream_layer_length_c * 0.032258064f,
                     g_stream_layer_width_c * 0.2f, g_stream_scroll_x_a, g_stream_scroll_v_a);
    gfx_build_textured_ring_strip(actor->position, direction, g_stream_span_a, g_stream_ring_radius_a, g_stream_strip_texture_c, g_stream_layer_param_c,
                     g_stream_layer_length_b * 0.032258064f,
                     g_stream_layer_width_b * 0.2f, g_stream_scroll_y_a, g_stream_scroll_u_a);
}
