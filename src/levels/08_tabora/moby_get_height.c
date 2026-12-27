#include "common.h"
#include "structs/water_pool.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/water.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/hero.h"
#include "game/render.h"


extern char *g_moby_pool_start_l08 __attribute__((sda));

/* Tuning words read by SpawnParticlesAndDrawGlowRings. */
extern float g_seesaw_spark_speed_min __attribute__((sda));
extern float g_seesaw_spark_speed_max __attribute__((sda));
extern float g_seesaw_step_speed_min __attribute__((sda));
extern float g_seesaw_step_speed_max __attribute__((sda));
extern unsigned char g_seesaw_spark_angle_byte __attribute__((sda));
extern int g_seesaw_spark_color_a __attribute__((sda));
extern int g_seesaw_spark_color_b __attribute__((sda));
extern float g_seesaw_spark_size_a __attribute__((sda));
extern float g_seesaw_spark_size_b __attribute__((sda));
extern int g_seesaw_ring_color_start __attribute__((sda));
extern int g_seesaw_ring_color_end __attribute__((sda));
extern int g_seesaw_ring_fade_param __attribute__((sda));
extern int g_seesaw_ring_size_param __attribute__((sda));
/* The frame counter: absolute loads, $gp in a delay slot. */
extern int g_level_frame_count_l08 MACRO_ADDR;
extern CameraSystem g_camera_l08;

extern void *part_spawn_hero_relative(void *, void *, int, float, unsigned char, unsigned char, int);
extern unsigned char *part_spawn_fading(void *, int, unsigned char, int, int, int, int, float);

/* Returns the height of the object with the given index, or 0 when there is none. */
float moby_get_height(int moby_index) {
    if (moby_index != -1)
        return ((Moby *)(g_moby_pool_start_l08 + ((unsigned int)moby_index << 8)))->position[2];
    return 0.0f;
}

/* Tells whether the linked object is switched on. */
int moby_is_linked_switched_on(int moby_index) {
    if (moby_index != -1) {
        if (*(unsigned char *)(*(unsigned char **)(g_moby_pool_start_l08
                                                  + ((unsigned int)moby_index << 8) + 0x68)
                              + 0x14) != 0)
            return 1;
    }
    return 0;
}


extern char g_water_spawn_table_zero[];
extern char g_water_spawn_table_one[];
extern char g_water_spawn_table_two[];
extern char g_water_spawn_table_three[];
extern int g_water_spawn_counts[2] __attribute__((sda));
/* Kind 7 consumes seven halfwords; the full owner extent remains unknown. */
extern u16 g_water_small_spawn_table[] SDATA(D_L08_001B01C8);
extern int g_water_small_spawn_value_a __attribute__((sda));
extern int g_water_small_spawn_value_b __attribute__((sda));
extern void water_start_effect(void);

/* Runs the shared spawn routines for the object, unless the level's player (the entity at
   g_hero.ship_moby, kind 0x45) is alive while the mode word at +0x2294 is 0x31. The count
   is the state's +0x10 plus an entry of g_water_spawn_counts picked by +0x18 (1 when -1); state
   0 sets the object up first and then shares state 1's step, state 2 has its own. */
/* Water object: runs the shared spawn routines that make the water splash and ripple effects. */
void water_update(Moby *owner)
{
    WaterBody water;
    Moby *hero = g_hero.ship_moby;
    WaterVars *vars;
    int spawn_count;

    if (hero != 0 && hero->oclass == MOBY_CLASS_FIGHTER_JET &&
        hero->state != MOBY_FREE && hero->state != MOBY_DELETED &&
        g_hero.state.current == HERO_STATE_RIDE)
        return;
    vars = owner->pvars;
    if (vars == 0)
        return;
    spawn_count = 1;
    if (vars->tile_group != -1)
        spawn_count = g_water_spawn_counts[vars->tile_group];
    spawn_count += vars->first_tile;
    water.tile_total = 7;
    water.tile_end = spawn_count;
    water.model_count = &g_water_small_spawn_value_a;
    water.model_words_used = &g_water_small_spawn_value_b;
    water.tiles = g_water_spawn_table_zero;
    water.tile_places = g_water_spawn_table_one;
    water.tile_blocks = g_water_small_spawn_table;
    water.tile_counts = g_water_spawn_counts;
    water.model_words = g_water_spawn_table_two;
    water.models = g_water_spawn_table_three;
    water.moby = owner;
    water.draw = water_start_effect;
    water.add_draw_callback = gfx_add_draw_callback_first;
    switch (owner->state) {
    case 0:
        water_init_object(&water);
        water_add_splash_entry(owner, vars->splash_height);
    case 1:
        water_update_controller(&water);
        break;
    case 2:
        water_advance_controller_state(&water);
        break;
    }
    water_update_ripple_patches(&water);
}

/* Tells whether the linked object is switched on. */
int seesaw_is_linked_switched_on(int moby_index) {
    if (moby_index != -1) {
        if (*(unsigned char *)(*(unsigned char **)(g_moby_pool_start_l08
                                                  + ((unsigned int)moby_index << 8) + 0x68)
                              + 0x14) != 0)
            return 1;
    }
    return 0;
}

/* After a one-in-four roll, spawns four particles from joint 0 whose velocity grows by a
   random step each time; then draws four rings between the moby and the point at
   D_L08_001B9B00, laid out as RAC1's update_gold_bolt_glow_rings lays out its rings: each
   ring's colour follows the frame counter, and its byte argument (the ring angle in RAC1)
   is the counter's low byte, doubled and/or inverted by the ring index. */
/* Spawns sparks and draws four glowing rings around the object that pulse with the frame counter. */
void SpawnParticlesAndDrawGlowRings(Moby *moby)
{
    VecQuad joint_pos, spark_velocity, velocity_step, ring_pos, ring_step;
    int spark_index;
    int ring_index;
    int angle_byte;
    float phase;
    float reciprocal, half, size;
    int ring_color;

    moby_transform_joint_to_world(moby, 0, &joint_pos);
    if (math_random_int_below(4) == 0) {
        vec_random_direction(&spark_velocity, g_seesaw_spark_speed_min * PER_SEC(1), g_seesaw_spark_speed_max * PER_SEC(1));
        angle_byte = g_seesaw_spark_angle_byte;
        part_spawn_hero_relative(&joint_pos, &spark_velocity, g_seesaw_spark_color_a, g_seesaw_spark_size_a, angle_byte, math_random_int_below(255), 0);
        for (spark_index = 2; spark_index >= 0; spark_index--) {
            vec_random_direction(&velocity_step, g_seesaw_step_speed_min * PER_SEC(1), g_seesaw_step_speed_max * PER_SEC(1));
            FastVecAdd(&spark_velocity, &spark_velocity, &velocity_step);
            angle_byte = g_seesaw_spark_angle_byte;
            part_spawn_hero_relative(&joint_pos, &spark_velocity, g_seesaw_spark_color_b, g_seesaw_spark_size_b, angle_byte, math_random_int_below(255), 0);
        }
    }
    FastVecSub(&ring_pos, g_camera_l08.pos, &joint_pos);
    vec_scale_to_length(&ring_pos, &ring_pos, -0.3f);
    vec_scale_to_length(&ring_step, &ring_pos, 0.1f);
    FastVecAdd(&ring_pos, &ring_pos, &joint_pos);
    reciprocal = 0.003921569f;
    half = 0.5f;
    size = 3.0f;
    for (ring_index = 0; ring_index < 4; ring_index++) {
        phase = IntToFloat(0xFF - ((g_level_frame_count_l08 + ring_index * 20) & 0xFF));
        ring_color = FastTweenColor(g_seesaw_ring_color_start, g_seesaw_ring_color_end, math_fabs(half - phase * reciprocal));
        angle_byte = g_level_frame_count_l08 & 0xFF;
        if (ring_index & 2)
            angle_byte = angle_byte * 2;
        if (ring_index & 1)
            angle_byte = 0xFF - angle_byte;
        part_spawn_fading(&ring_pos, ring_color, angle_byte, g_seesaw_ring_size_param, g_seesaw_ring_fade_param, 2, 0,
                      (IntToFloat(ring_index) + size)
                          * (moby->scale / moby->pclass->scale));
        FastVecAdd(&ring_pos, &ring_pos, &ring_step);
    }
}
