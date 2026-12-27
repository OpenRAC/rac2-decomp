#include "common.h"
#include "moby_classes.h"
#include "vector_math.h"
#include "game/gameplay.h"


#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
extern u32 g_current_map_index MACRO_ADDR;
extern s32 g_bolt_amount_by_level[];
extern void part_spawn_bolt_pickups_pal(u8 *, s32, s32, s32, s32, s32, f32);

/* Spawns bolt pickups scaled by the level's bolt amount; the hero standing close gives mode 3. */
void part_spawn_scaled_bolts_pal(Moby *object, s32 multiplier, f32 height) {
    s32 flags = 1;
    u32 level;
    s32 amount;

    if (fast_vec_dist(object->position, g_hero.motion.pos) < 7.0f)
        flags = 3;
    level = g_current_map_index;
    if (level > 25)
        level = LEVEL_WUPASH_NEBULA;
    amount = g_bolt_amount_by_level[level] * multiplier - 1;
    part_spawn_bolt_pickups_pal(object, amount, amount, flags, -1, 0, height);
}


extern void resident_msg_box_init_localized(void);

/* Resets the particle effects (PAL). */
void part_reset_effects_pal(void)
{
    resident_msg_box_init_localized();
}

extern Moby *cam_moby_create_pal(char *, int, int, int, void *, void *, void *, unsigned char, float, float);
extern void glow_fade_update_pal(char *);

/* Spawn count effects around origin, tinted by color (0xAABBGGRR). */
void part_spawn_glow_fade_effects_pal(char *owner, void *origin, int count, int mode,
                       void *velocity_origin, int color, Vec4 *fixed_rotation,
                       float radius, float speed, float low_scale, float high_scale)
{
    Vec4 velocity, position, rotation, random_rotation;
    Moby *effect;
    char *payload;
    int kind, variant;
    int red, green, blue, alpha_or_tinted;
    u32 packed;
    int i;
    float life;
    for (i = 0; i < count; i++) {
        vec_random_direction(&velocity, 0.0f, speed * 0.020000001f);
        FastVecAdd(&velocity, &velocity, velocity_origin);
        vec_random_direction(&position, 0.0f, radius);
        FastVecAdd(&position, &position, origin);
        random_rotation.q = 0;
        random_rotation.f[0] = math_random_angle();
        random_rotation.f[2] = math_random_angle();
        rotation.q = (VecQuad)random_rotation.q;
        if (fixed_rotation != 0)
            qcopy(&rotation, fixed_rotation);
        kind = mode ? 2 : 1;
        variant = math_random_int_below(4);
        life = math_random_float_range(10.0f, 20.0f);
        effect = cam_moby_create_pal(owner, kind, MOBY_CLASS_FALLING_DEBRIS, variant, &position, &rotation, &velocity,
                               0xff, 180.0f, life);
        if (effect != 0) {
            *(void (**)(char *))&effect->update = glow_fade_update_pal;
            red = color & 0xff;
            alpha_or_tinted = (unsigned int)color >> 24;
            effect->scale = effect->pclass->scale
                                        * math_random_float_range(low_scale, high_scale);
            blue = (color >> 16) & 0xff;
            green = (color >> 8) & 0xff;
            payload = effect->pvars;
            set_moby_color(effect, red, green, blue);
            ((unsigned char *)effect)[0x23] = alpha_or_tinted;
            if (red != green || red != blue)
                alpha_or_tinted = 1;
            else
                alpha_or_tinted = 0;
            packed = alpha_or_tinted << 24;
            packed |= blue << 16;
            packed |= green << 8;
            packed |= red;
            *(u32 *)(payload + 0x50) = packed;
        }
    }
}
