#include "common.h"
#include "pal_units.h"
#include "structs/impact.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "structs/camera.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "pvars/mothership.h"

extern Moby *g_mothership_boss_moby __attribute__((sda));
extern int g_charged_blast_timer_l23 __attribute__((sda));
extern VecQuad g_boss_effect_position;
extern float g_boss_gun_vec_scale_a __attribute__((sda));
extern float g_boss_gun_vec_scale_b __attribute__((sda));
extern float g_mothership_hit_damage_floor MACRO_ADDR;
extern int g_boss_fight_timer;
extern CameraSystem g_camera_l23;
extern void boss_pick_strongest_generator(void);
extern void boss_start_fight_once_pal(void);
extern void gfx_start_color_fade_pal(void *, void *);
extern Moby *cam_moby_create_pal(void *, int, int, int, void *, void *, void *, float, float, unsigned char);
extern void moby_fade_out_update_pal(unsigned char *);
extern void part_spawn_hit_sparks_l23_pal(char *);
extern void cancel_hero_item_animation_pal(void);
extern s32 hero_set_move_state_l22_pal(int, int);
extern void gfx_update_color_fade_pal(void *, void *);
extern int part_spawn_damage_debris_pal(void *, void *, void *);

/* the boss shield: while it is down, takes the hits of the shots that reach it; while it is up,
   sums the strength of the live generators into the shield measure */
void UpdateShieldHitsAndStrength_pal(Moby *moby) {
    char tmp[16];
    float vec[4];
    float mtx[16];
    MothershipVars *st = g_mothership_boss_moby->pvars;
    Impact *hit;
    float total;
    int i;

    boss_pick_strongest_generator();
    fast_dec_word_timer(&g_boss_fight_timer);
    if (st->hatch_index == -1 && st->held == 0) {
        FastVecScale(tmp, moby->rot_rows[2], g_boss_gun_vec_scale_a);
        FastVecAdd(tmp, tmp, moby->position);
        qcopy(&g_boss_effect_position, tmp);
        hit = moby_get_hit(moby, 0x30000, 0);
        moby->hit_slot = MOBY_NO_HIT;
        FastDecTimer((u8 *)st + 0x26);
        if (hit != 0) {
            if (st->info.hit_timer != 0 || st->was_active != 0
                || (((int)hit->source) == (int)g_hero.moby && g_charged_blast_timer_l23 < 0)) {
                hit = 0;
                if (st->was_active != 0 && st->info.hit_timer == 0)
                    boss_start_fight_once_pal();
            }
            if (hit != 0) {
                st->reaction.fade.color[0] = 0xFF;
                gfx_start_color_fade_pal(moby, (u8 *)st + 0x140);
                if (moby->parts_left != 0) {
                    for (i = 0; i < 4; i++) {
                        float angle;
                        float speed;
                        Moby *child;

                        angle = FastAddRotations(math_random_signed_float_range(90.0f, 120.0f) * DEG(1),
                                              g_camera_l23.rot[2]);
                        speed = math_random_float_range(2.0f, 4.0f) * PAL_SPEED(PER_SEC(1));
                        vec[0] = FastCos(angle) * speed;
                        vec[1] = FastSin(angle) * speed;
                        vec[2] = 0.0f;
                        vec[2] = math_random_float_range(5.0f, 8.0f) * PAL_SPEED(PER_SEC(1));
                        child = cam_moby_create_pal(moby, 1, moby->oclass, i, moby->position,
                                              moby->rot, vec, 90.0f, 15.0f, 0xFF);
                        if (child != 0)
                            child->update = (void *)moby_fade_out_update_pal;
                    }
                    moby->parts_left = 0;
                }
                part_spawn_hit_sparks_l23_pal(hit->source);
                st->info.health -= hit->damage;
                st->info.hit_timer = 17;
                if (st->info.health <= 0.0f) {
                    moby_set_state(moby, 4, 0);
                    g_hero.state.current = HERO_STATE_IDLE;
                    cancel_hero_item_animation_pal();
                    release_moby_animation_slot(g_hero.moby, &g_hero.giant_clank_shoot_anim);
                    g_hero.giant_clank_shoots = 0;
                    hero_set_move_state_l22_pal(HERO_STATE_IDLE, 1);
                    return;
                }
            }
        }
        gfx_update_color_fade_pal(moby, (u8 *)st + 0x140);
        part_spawn_damage_debris_pal(moby, st->parts.thresholds, &st->info.health);
    } else {
        char *held;

        total = st->part_health * (float)st->part_health_step;
        if (st->hatch_index != -1) {
            int k;

            moby_transform_joint_point(moby, st->hatch_index + 1, mtx);
            FastVecScale(tmp, (char *)(mtx + 4), g_boss_gun_vec_scale_b);
            FastVecAdd(tmp, tmp, moby->position);
            qcopy(&g_boss_effect_position, tmp);
            for (k = 0; k < 5; k++) {
                char *gen = ((char **)(st->links))[k];

                if (gen != 0) {
                    float v = *(float *)(*(char **)(gen + 0x68) + 0x20);

                    if (g_mothership_hit_damage_floor < v)
                        total += v;
                }
            }
        } else {
            FastVecScale(tmp, moby->rot_rows[2], g_boss_gun_vec_scale_a);
            FastVecAdd(tmp, tmp, moby->position);
            qcopy(&g_boss_effect_position, tmp);
        }
        held = st->held;
        if (held != 0) {
            float h = ((MothershipVars *)((Moby *)held)->pvars)->info.health;

            if (h >= 0.0f) {
                total += h;
            } else {
                DeleteMoby(held);
                st->held = 0;
                st->info.hit_timer = 25;
            }
        }
        if (moby->parts_left != 0)
            total += st->core_health * (float)st->part_health_step;
        st->info.health = total;
    }
}
