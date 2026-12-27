#include "common.h"
#include "units.h"
#include "structs/glow_rings.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/hit_info.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/render.h"
#include "game/camera.h"
#include "game/collision.h"

/* flying_shot_update_l23 is a unit of its own: it reads $gp data (-G8) and needs the opt-in
   quadword-copy profile and its scheduling barrier (-frac2-qcopy -frac2-qcopy-barrier,
   config/cflags.txt), which give retail's grouped `lq`/`sq` with register addresses and keep
   the instructions around those copies on their own side of them. The copy into vecB goes
   through a TI16 temporary, which keeps it the plain displaced `lq`/`sq` retail has there. */


/* the last ray hit: the object struck at +0x18 and the point at +0x20 */


extern CollisionHit g_collision_hit_l23;

/* sda on this 16-byte array keeps its address one unsplit `la` (the assembler's lui/addiu
   pair), which no delay slot takes: retail's `beql` after CollLine then fills from the
   no-hit arm */
extern float g_player_target_point[4] __attribute__((sda));

extern float g_flying_shot_vel_max_a __attribute__((sda));

extern float g_flying_shot_vel_step_a __attribute__((sda));

extern float g_flying_shot_vel_max_d __attribute__((sda));

extern float g_flying_shot_vel_step_d __attribute__((sda));

extern float g_flying_shot_vel_max_b __attribute__((sda));

extern float g_flying_shot_vel_step_b __attribute__((sda));

extern float g_flying_shot_vel_max_c __attribute__((sda));

extern float g_flying_shot_vel_step_c __attribute__((sda));

extern float g_flying_shot_spin_degrees __attribute__((sda));

extern float g_flying_shot_hit_distance __attribute__((sda));


/* returns the spawned effect (`daddu $v0,$s4` before its return); with a void prototype the
   call keeps `$v0 = 1`'s stack store tied to the next `lq $v0`, and sched2 issues it early */
extern void *SpawnExplosion(void *, s32, s32, s32, s32, s32, s32, s32, float, float, s32, s32, s32, s32);

extern char *part_create_flash(void *, s32, s32, s32, s32, s32, s32, s32, float, s32, s32);


extern void blast_projectile_draw_glow(u8 *);

/* per-frame update of the object whose state at +0x68 holds a direction vector, a frame counter
   and a clamped velocity: it ends the object after 0xF0 frames; in state 0 it casts a ray along
   the direction and, on a hit, spawns the hit effects (the first arm when the player is struck
   or the hit is near, else a second probe) and leaves, otherwise it moves the object; state 1
   spawns the burst and removes it. It then integrates the velocity, turns two matrix rows and
   registers the next update. */
/* Per-frame update of a flying shot. It checks what the shot hits, plays hit effects and
   removes it, or moves it on and turns it. */
void flying_shot_update_l23_pal(Moby *moby) {
    GlowRings *vars = moby->pvars;
    VecQuad target[1];
    HitInfo rayProbe;
    VecQuad vecA[1];
    VecQuad vecB[1];
    HitInfo missProbe;

    if (moby->command == 0) {
        vars->timer[1] += 1;
        if (vars->timer[1] > 0xF0) {
            if (moby->command == 0) {
                moby_set_state(moby, 1, -1);
            }
        }
        switch (moby->state) {
        case 0: {
            FastVecAdd(target, moby->position, vars);
            make_hit_descriptor(&rayProbe, moby, 0x90003, vars, vars->spin_speed[1]);
            rayProbe.source_class = (u16)moby->oclass;
            if (CollLine(moby->position, target, 0, moby, 0) != 0) {
                float dist = fast_vec_dist(g_player_target_point, g_collision_hit_l23.point.f);
                Moby *player = g_hero.moby;
                s32 isPlayer = (u8 *)g_collision_hit_l23.moby == (unsigned char *)player;

                if (isPlayer || dist < g_flying_shot_hit_distance) {
                    VecQuad posCopy;
                    s32 radius;

                    FastVecScale(vecA, player->rot_rows[2], 3.5f);
                    FastVecAdd(vecA, vecA, g_hero.motion.pos);
                    SpawnExplosion(vecA, 1, 5, 5, 5, 0x19, 0x4B, 0, 1.5f, 20.0f, 0, 1, 0, 0);
                    radius = vars->spin_speed[1];
                    posCopy = *(VecQuad *)moby->position;
                    vecB[0] = posCopy;
                    cam_play_effect_on_target(moby, 0x10007, radius, vecB, 0, 0);
                    if (isPlayer) {
                        snd_start_in_slot(0x20, 0, 0);
                    }
                    if (moby->command == 0) {
                        moby_set_state(moby, 1, -1);
                    }
                } else {
                    vecA[0] = *(VecQuad *)vars;
                    FastVecScale(vecA, vecA, 3.0f);
                    ((float *)vecA)[2] = 1.0f;
                    ((float *)vecA)[3] = HIT_PUSH_MARK;
                    make_hit_descriptor(&missProbe, moby, 0x90003, vecA, vars->spin_speed[1]);
                    missProbe.strength = 1;
                    missProbe.source_class = (u16)moby->oclass;
                    missProbe.kind = 0;
                    if (moby->command == 0) {
                        moby_set_state(moby, 1, -1);
                    }
                }
                return;
            }
            if (moby->command == 0) {
                *(VecQuad *)moby->position = target[0];
            }
            FastVecScale(vecA, vars, -0.5f);
            vec_clear_128(vecB);
            break;
        }
        case 1:
            part_create_flash(moby->position, 0, 0x19, 0x19, 0x19, 0x19, 0, 0, 4.5f, 1, 0);
            DeleteMoby(moby);
            return;
        }
    }
    vars->size[0] += g_flying_shot_vel_step_a;
    vars->size[1] += g_flying_shot_vel_step_b;
    vars->size[2] += g_flying_shot_vel_step_c;
    vars->size[3] += g_flying_shot_vel_step_d;
    if (vars->size[0] > g_flying_shot_vel_max_a) {
        vars->size[0] = g_flying_shot_vel_max_a;
    }
    if (vars->size[1] > g_flying_shot_vel_max_b) {
        vars->size[1] = g_flying_shot_vel_max_b;
    }
    if (vars->size[2] > g_flying_shot_vel_max_c) {
        vars->size[2] = g_flying_shot_vel_max_c;
    }
    if (vars->size[3] > g_flying_shot_vel_max_d) {
        vars->size[3] = g_flying_shot_vel_max_d;
    }
    math_apply_axis_rotation_to_quat(moby->rot_rows[2], moby->rot_rows[2], moby->rot_rows[1], g_flying_shot_spin_degrees * DEG(1));
    math_apply_axis_rotation_to_quat(moby->rot_rows, moby->rot_rows, moby->rot_rows[1], g_flying_shot_spin_degrees * DEG(1));
    gfx_add_draw_callback_third(blast_projectile_draw_glow, moby);
}
