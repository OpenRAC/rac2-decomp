#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct DamoselEnemyHandleVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 damage_ratio;
    /* 0x24 */ u8 pad_24[0x2];
    /* 0x26 */ s16 timer;
    /* 0x28 */ u8 pad_28[0x11F];
    /* 0x147 */ u8 unk_147;
} DamoselEnemyHandleVars;

extern float g_mothership_hit_damage_scale __attribute__((sda));
extern float g_mothership_hit_damage_floor __attribute__((sda));
extern char *g_mothership_boss_moby __attribute__((sda));
extern char g_hero_l23_state_block[];
extern char *moby_get_hit(char *, int, int);
extern int FastDecTimer(char *);
extern int mothership_is_held(void);
extern void boss_start_fight_once_pal(void);
extern void gfx_start_color_fade_pal(char *, char *);
extern void gfx_update_color_fade_pal(char *, char *);
extern void part_l23_spawn_hit_sparks_pal(char *);
extern void mothership_attach_hit_effect(char *);
extern float math_random_signed_float_range(float, float);
extern float FastAddRotations(float, float);
extern float math_random_float_range(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern char *cam_moby_create_pal(char *, int, int, int, char *, char *, float *, float, float, int);
extern void moby_fade_out_update_pal(void);

/* Updates the hit state of the object, and when its mask word still has bits set, spawns one
   particle per set bit (at most ten, fewer the fuller the value at +0x20 is), each launched at
   a random angle and speed, and clears the bit. */
/* Handles hits on the mothership: counts the damage, spawns hit sparks and flies off pieces by their mask. (PAL) */
void enemy_handle_hit_sparks_pal(Moby *moby) {
    DamoselEnemyHandleVars *vars = moby->pvars;
    char *hit;
    int spark_count;
    int i;
    float vec[3];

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
        vars->unk_147 = 0xFF;
        gfx_start_color_fade_pal(moby, (char *)vars + 0x140);
        part_l23_spawn_hit_sparks_pal(*(char **)(hit + 0x20));
        if (vars->damage_ratio <= g_mothership_hit_damage_floor) {
            mothership_attach_hit_effect(hit);
            vars->damage_ratio = g_mothership_hit_damage_floor;
        } else {
            vars->damage_ratio = vars->damage_ratio - *(float *)(hit + 0x2C);
        }
        if (vars->damage_ratio <= g_mothership_hit_damage_floor)
            vars->damage_ratio = g_mothership_hit_damage_floor;
        if (*(short *)(*(char **)(hit + 0x20) + 0xAA) != 0x118F)
            vars->timer = 0x11;
        if (moby->parts_left != 0) {
            float health_ratio;

            health_ratio = vars->damage_ratio / g_mothership_hit_damage_scale;
            spark_count = 10 - (int)(health_ratio * 10.0f);
            if (vars->damage_ratio <= g_mothership_hit_damage_floor)
                spark_count = 10;
            for (i = 0; i < spark_count; i++) {
                int mask = moby->parts_left;

                if ((mask >> i) & 1) {
                    float angle, speed;
                    char *spark;
                    char *state_block = g_hero_l23_state_block;
                    float spread = 90.0f;
                    float per_tick = 0.020000001f;
                    float to_rad = 0.017453294f;

                    moby->parts_left = mask & ~(1 << i);
                    angle = FastAddRotations(math_random_signed_float_range(spread, 120.0f) * to_rad,
                                          *(float *)(state_block + 0x158));
                    speed = math_random_float_range(2.0f, 4.0f) * per_tick;
                    vec[0] = FastCos(angle) * speed;
                    vec[1] = FastSin(angle) * speed;
                    vec[2] = 0.0f;
                    vec[2] = math_random_float_range(5.0f, 8.0f) * per_tick;
                    spark = cam_moby_create_pal(moby, 1, moby->oclass, i, moby->position, moby->rot,
                                      vec, spread, 15.0f, 0xFF);
                    if (spark != 0)
                        *(void (**)(void))(spark + 0x64) = moby_fade_out_update_pal;
                }
            }
        }
    }
    gfx_update_color_fade_pal(moby, (char *)vars + 0x140);
}
