#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/damosel_orbit_boss_part.h"

/* func_L23_004278D8 is a unit of its own: it reads $gp (hence -g8), and it is built with -g,
   whose line label in front of the division makes the assembler pad it with retail's two nops
   (the effect func_L23_004160B0 uses). The division stays in a statement of its own.
   Measured on this body:
   - D_L23_001B36FC is a plain extern: it comes out absolute (`lui $at` + `lwc1`) outside a delay
     slot, as retail; marked sda it would be one $gp-relative load;
   - the particle emitter is func_L23_004160B0's, with its constants in the same order (90.0f,
     1/60, pi/180 as locals of the loop body) and `vec[2]` stored twice. */

extern u8 *g_mothership_boss_moby __attribute__((sda));

extern s32 g_charged_l23_blast_timer __attribute__((sda));


extern float g_mothership_max_health;

extern char g_hero_l23_state_block[];

extern u8 *moby_get_hit(u8 *, s32, s32);

extern int FastDecTimer(u8 *);

extern s32 mothership_is_attack_state(void);

extern s32 mothership_is_held(void);

extern void boss_start_fight_once(void);

extern void gfx_start_color_fade(u8 *, u8 *);

extern void gfx_update_color_fade(u8 *, u8 *);

extern void part_l23_spawn_hit_sparks(u8 *);

extern float math_random_signed_float_range(float, float);

extern float FastAddRotations(float, float);

extern float math_random_float_range(float, float);

extern float FastCos(float);

extern float FastSin(float);

extern u8 *cam_moby_create(u8 *, s32, s32, s32, u8 *, u8 *, float *, float, float, s32);

extern void moby_fade_out_update(void);

/* Hit handler of the object: takes the damage of the object that hit it (unless the shield state
   or the hit filter rejects the hit), then spawns one particle per set bit of the mask word, at
   most ten, fewer the more of the timer is left. */
/* Handles hits on the boss part. It takes damage, ignores some hits, and throws out small
   pieces as it loses health. */
void boss_part_handle_hit(Moby *moby) {
    DamoselOrbitBossPartVars *vars = moby->pvars;
    u8 *hit;
    s32 piece_count;
    s32 i;
    float vec[3];

    hit = moby_get_hit(moby, 0x30000, 1);
    moby->hit_slot = MOBY_NO_HIT;
    FastDecTimer(&vars->info.hit_timer);
    if (hit != 0) {
        if (mothership_is_attack_state() == 0 || vars->info.hit_timer != 0 ||
            (g_mothership_boss_moby != 0 && mothership_is_held() != 0) ||
            (*(s32 *)(hit + 0x20) == (s32)g_hero.moby && g_charged_l23_blast_timer < 0)) {
            if (mothership_is_held() != 0)
                boss_start_fight_once();
            hit = 0;
        }
    }
    if (hit != 0) {
        vars->info.health = vars->info.health - *(float *)(hit + 0x2C);
        if (vars->info.health > 0.0f) {
            vars->reaction.fade.color[0] = 0xFF;
            gfx_start_color_fade(moby, &vars->reaction.fade.timer);
            part_l23_spawn_hit_sparks(*(u8 **)(hit + 0x20));
            if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) != 0x118F)
                vars->info.hit_timer = 0x14;
            if (moby->parts_left != 0) {
                float health_ratio;

                health_ratio = vars->info.health / g_mothership_max_health;
                piece_count = 10 - (s32)(health_ratio * 10.0f);
                for (i = 0; i < piece_count; i++) {
                    s32 mask = moby->parts_left;

                    if ((mask >> i) & 1) {
                        float angle, speed;
                        u8 *piece;
                        u8 *base = (u8 *)g_hero_l23_state_block;
                        float spread = 90.0f;
                        float per_tick = 0.016666668f;
                        float to_rad = 0.017453294f;

                        moby->parts_left = mask & ~(1 << i);
                        angle = FastAddRotations(math_random_signed_float_range(spread, 120.0f) * to_rad,
                                              *(float *)(base + 0x158));
                        speed = math_random_float_range(2.0f, 4.0f) * per_tick;
                        vec[0] = FastCos(angle) * speed;
                        vec[1] = FastSin(angle) * speed;
                        vec[2] = 0.0f;
                        vec[2] = math_random_float_range(5.0f, 8.0f) * per_tick;
                        piece = cam_moby_create(moby, 1, moby->oclass, i, moby->position, moby->rot,
                                          vec, spread, 15.0f, 0xFF);
                        if (piece != 0)
                            *(void (**)(void))(piece + 0x64) = moby_fade_out_update;
                    }
                }
            }
        }
    }
    gfx_update_color_fade(moby, &vars->reaction.fade.timer);
}
