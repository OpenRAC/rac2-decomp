/* Sparkles at a moby, a flag of a linked moby, and the sprites of a lock-on. */
#include "structs/particle.h"
#include "structs/moby.h"
#include "vector_math.h"

/* ---- Sparkles ---- */

/* The part of Moby.pvars that part_spawn_sparkles reads. */
typedef struct {
    u8 unk_00[0x57];
    /* 0x57 */ u8 other_color;
} SparkleVars;

extern char g_camera_eye_state[];
extern float g_sparkle_time_min __attribute__((sda)); /* factors of the speed, a second */
extern float g_sparkle_time_max __attribute__((sda));
extern u8 g_sparkle_kind __attribute__((sda)); /* its life in frames, whatever the name says */
extern int g_sparkle_effect_default __attribute__((sda)); /* these three are colours */
extern int g_sparkle_effect_third __attribute__((sda));
extern int g_sparkle_effect_alt __attribute__((sda));
extern float g_sparkle_scale __attribute__((sda));
extern float g_sparkle_scale_third __attribute__((sda));
extern char g_hero_state_block[];
extern void math_apply_axis_rotation_to_quat(void *out, void *vector, void *axis, float angle);
extern Particle *part_spawn_hero_relative(void *position, void *velocity, int color, int life, int spin, int mode,
                                          float size);

/* Spawns two sparkles at a moby that fly off together, in a random direction across the view. */
void part_spawn_sparkles(Moby *moby)
{
    char to_camera[16];
    char speed[16];
    char velocity[16];
    SparkleVars *vars;
    char *basis;
    int color;
    u8 life;
    u8 spin;

    vars = moby->pvars;
    FastVecSub(to_camera, g_camera_eye_state, moby->position);
    basis = g_hero_state_block;
    FastVecScale(speed, basis,
                 math_random_float_range(g_sparkle_time_min * 0.016666668f, g_sparkle_time_max * 0.016666668f));
    math_apply_axis_rotation_to_quat(velocity, speed, to_camera, math_random_angle());

    color = (vars->other_color != 0) ? g_sparkle_effect_alt : g_sparkle_effect_default;
    life = g_sparkle_kind;
    spin = math_random_int_below(255);
    part_spawn_hero_relative(moby->position, velocity, color, life, spin, 1, g_sparkle_scale);

    life = g_sparkle_kind;
    spin = math_random_int_below(255);
    part_spawn_hero_relative(moby->position, velocity, g_sparkle_effect_third, life, spin, 1, g_sparkle_scale_third);
}

/* ---- The linked moby ---- */

/* The part of its Moby.pvars that is set here. */
typedef struct {
    u8 unk_00[0x28];
    /* 0x28 */ s32 is_set;
} LinkedVars;

extern Moby *g_linked_moby_private_data __attribute__((sda));

/* Turns on a flag in the private data of the linked moby, if there is one. */
void moby_set_linked_flag(void)
{
    Moby *moby = g_linked_moby_private_data;

    if (moby != 0) {
        LinkedVars *vars = moby->pvars;

        vars->is_set = 1;
    }
}

/* ---- Lock-on ---- */

extern float g_lock_on_sprite_angle __attribute__((sda));
extern char g_emitter_origin[] __attribute__((sda));
extern void gfx_draw_owner_effect_slots(void *owner);
extern void gfx_draw_billboard_quad(char *position, int texture, unsigned int color, int, float size, float, float);

/* Draws the effects of an owner and the three sprites of its lock-on, which pulse together. */
void lock_on_draw_sprites(void *owner)
{
    float angle = FastAddRotations(g_lock_on_sprite_angle, 0.125f);
    float pulse;
    float green_size;
    float white_size;
    float glow_size;
    int green;
    int white;
    int glow;

    g_lock_on_sprite_angle = angle;
    pulse = math_fast_sin_or_cos_a(angle);
    pulse = (pulse + 1.0f) * 0.5f;
    white_size = pulse * 0.0625f + 0.0625f;
    glow_size = pulse * 0.19999999f + 0.15f;
    green_size = pulse * 0.125f + 0.125f;

    green = FastTweenColor(0x2F007F00, 0x3F007F00, pulse);
    white = FastTweenColor(0x2F7F7F7F, 0x5F7F7F7F, pulse);
    glow = FastTweenColor(0x10003F00, 0x10003F00, pulse);

    gfx_draw_owner_effect_slots(owner);
    /* Each is drawn a little nearer than the one before (assumed). */
    gfx_draw_billboard_quad(g_emitter_origin, 49, green, 1, green_size, 0.125f, 0.0f);
    gfx_draw_billboard_quad(g_emitter_origin, 49, white, 1, white_size, 0.124f, 0.0f);
    gfx_draw_billboard_quad(g_emitter_origin, 11, glow, 1, glow_size, 0.123f, 0.0f);
}
