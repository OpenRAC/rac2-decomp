#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/moby_blocks.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselEnemyHandleVars {
    /* 0x000 */ u8 pad_000[0x20];
    /* 0x20 */ f32 damage_ratio;
    /* 0x024 */ u8 pad_024[0x2];
    /* 0x26 */ s16 timer;
    /* 0x028 */ u8 pad_028[0x118];
    /* 0x140 */ ColorFade fade;
} DamoselEnemyHandleVars;

extern float g_mothership_hit_damage_scale __attribute__((sda));
extern float g_mothership_hit_damage_floor __attribute__((sda));
extern Moby *g_mothership_boss_moby __attribute__((sda));
extern char g_camera_l23[];
extern int mothership_is_held(void);
extern void boss_start_fight_once_pal(void);
extern void gfx_start_color_fade_pal(char *, char *);
extern void gfx_update_color_fade_pal(char *, char *);
extern void part_spawn_hit_sparks_l23_pal(char *);
extern void mothership_attach_hit_effect(char *);
extern Moby *cam_moby_create_pal(char *, int, int, int, char *, char *, float *, float, float, int);
extern void moby_fade_out_update_pal(void);

/* Updates the hit state of the object, and when its mask word still has bits set, spawns one
   particle per set bit (at most ten, fewer the fuller the value at +0x20 is), each launched at
   a random angle and speed, and clears the bit. */
/* Handles hits on the mothership: counts the damage, spawns hit sparks and flies off pieces by their mask. (PAL) */
void enemy_handle_hit_sparks_pal(Moby *moby) {
    DamoselEnemyHandleVars *vars = moby->pvars;
    Impact *hit;
    int particle_count;
    int i;
    float velocity[3];

    hit = moby_get_hit(moby, 0x30000, 1);
    moby->hit_slot = MOBY_NO_HIT;
    FastDecTimer(&vars->timer);
    if (hit != 0) {
        if (vars->timer != 0 || (g_mothership_boss_moby != 0 && mothership_is_held() != 0)) {
            if (mothership_is_held() != 0)
                boss_start_fight_once_pal();
            hit = 0;
        }
    }
    if (hit != 0) {
        vars->fade.color[0] = 0xFF;
        gfx_start_color_fade_pal(moby, (char *)vars + 0x140);
        part_spawn_hit_sparks_l23_pal(hit->source);
        if (vars->damage_ratio <= g_mothership_hit_damage_floor) {
            mothership_attach_hit_effect(hit);
            vars->damage_ratio = g_mothership_hit_damage_floor;
        } else {
            vars->damage_ratio = vars->damage_ratio - hit->damage;
        }
        if (vars->damage_ratio <= g_mothership_hit_damage_floor)
            vars->damage_ratio = g_mothership_hit_damage_floor;
        if (hit->source->oclass != MOBY_CLASS_HOMING_SHOT_4)
            vars->timer = 0x11;
        if (moby->parts_left != 0) {
            float health_ratio;

            health_ratio = vars->damage_ratio / g_mothership_hit_damage_scale;
            particle_count = 10 - (int)(health_ratio * 10.0f);
            if (vars->damage_ratio <= g_mothership_hit_damage_floor)
                particle_count = 10;
            for (i = 0; i < particle_count; i++) {
                int mask = moby->parts_left;

                if ((mask >> i) & 1) {
                    float angle, speed;
                    Moby *particle;
                    char *base = g_camera_l23;
                    float spread = 90.0f;
                    float per_tick = PAL_SPEED(PER_SEC(1));
                    float to_rad = DEG(1);

                    moby->parts_left = mask & ~(1 << i);
                    angle = FastAddRotations(math_random_signed_float_range(spread, 120.0f) * to_rad,
                                          *(float *)(base + 0x158));
                    speed = math_random_float_range(2.0f, 4.0f) * per_tick;
                    velocity[0] = FastCos(angle) * speed;
                    velocity[1] = FastSin(angle) * speed;
                    velocity[2] = 0.0f;
                    velocity[2] = math_random_float_range(5.0f, 8.0f) * per_tick;
                    particle = cam_moby_create_pal(moby, 1, moby->oclass, i, moby->position, moby->rot,
                                      velocity, spread, 15.0f, 0xFF);
                    if ((char *)particle != 0)
                        particle->update = moby_fade_out_update_pal;
                }
            }
        }
    }
    gfx_update_color_fade_pal(moby, (char *)vars + 0x140);
}
