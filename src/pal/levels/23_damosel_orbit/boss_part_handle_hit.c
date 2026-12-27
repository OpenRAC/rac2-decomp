#include "common.h"
#include "moby_classes.h"
#include "pal_units.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/damosel_orbit_boss_part.h"
#include "structs/camera.h"
extern Moby *g_mothership_boss_moby __attribute__((sda));
extern s32 g_charged_blast_timer_l23 __attribute__((sda));
extern float g_mothership_max_health;
extern CameraSystem g_camera_l23;
extern s32 mothership_is_attack_state(void);
extern s32 mothership_is_held(void);
extern void boss_start_fight_once_pal(void);
extern void gfx_start_color_fade_pal(u8 *, u8 *);
extern void gfx_update_color_fade_pal(u8 *, u8 *);
extern void part_spawn_hit_sparks_l23_pal(u8 *);
extern Moby *cam_moby_create_pal(u8 *, s32, s32, s32, u8 *, u8 *, float *, float, float, s32);
extern void moby_fade_out_update_pal(void);

/* Hit handler of the object: takes the damage of the object that hit it (unless the shield state
   or the hit filter rejects the hit), then spawns one particle per set bit of the mask word, at
   most ten, fewer the more of the timer is left. */
void boss_part_handle_hit_pal(Moby *moby) {
    DamoselOrbitBossPartVars *vars = moby->pvars;
    Impact *hit;
    s32 piece_count;
    s32 i;
    float vec[3];

    hit = moby_get_hit(moby, 0x30000, 1);
    moby->hit_slot = MOBY_NO_HIT;
    FastDecTimer(&vars->info.hit_timer);
    if (hit != 0) {
        if (mothership_is_attack_state() == 0 || vars->info.hit_timer != 0 ||
            (g_mothership_boss_moby != 0 && mothership_is_held() != 0) ||
            (((s32)hit->source) == (s32)g_hero.moby && g_charged_blast_timer_l23 < 0)) {
            if (mothership_is_held() != 0)
                boss_start_fight_once_pal();
            hit = 0;
        }
    }
    if (hit != 0) {
        vars->info.health = vars->info.health - hit->damage;
        if (vars->info.health > 0.0f) {
            vars->reaction.fade.color[0] = 0xFF;
            gfx_start_color_fade_pal(moby, &vars->reaction.fade.timer);
            part_spawn_hit_sparks_l23_pal(hit->source);
            if (hit->source->oclass != MOBY_CLASS_HOMING_SHOT_4)
                vars->info.hit_timer = 0x11;
            if (moby->parts_left != 0) {
                float health_ratio;

                health_ratio = vars->info.health / g_mothership_max_health;
                piece_count = 10 - (s32)(health_ratio * 10.0f);
                for (i = 0; i < piece_count; i++) {
                    s32 mask = moby->parts_left;

                    if ((mask >> i) & 1) {
                        float angle, speed;
                        Moby *piece;
                        CameraSystem *base = &g_camera_l23;
                        float spread = 90.0f;
                        float per_tick = PAL_SPEED(PER_SEC(1));
                        float to_rad = DEG(1);

                        moby->parts_left = mask & ~(1 << i);
                        angle = FastAddRotations(math_random_signed_float_range(spread, 120.0f) * to_rad,
                                              base->rot[2]);
                        speed = math_random_float_range(2.0f, 4.0f) * per_tick;
                        vec[0] = FastCos(angle) * speed;
                        vec[1] = FastSin(angle) * speed;
                        vec[2] = 0.0f;
                        vec[2] = math_random_float_range(5.0f, 8.0f) * per_tick;
                        piece = cam_moby_create_pal(moby, 1, moby->oclass, i, moby->position, moby->rot,
                                          vec, spread, 15.0f, 0xFF);
                        if ((unsigned char *)piece != 0)
                            piece->update = moby_fade_out_update_pal;
                    }
                }
            }
        }
    }
    gfx_update_color_fade_pal(moby, &vars->reaction.fade.timer);
}
