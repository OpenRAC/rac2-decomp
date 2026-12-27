#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/render.h"

/* trail_projectile_update_l06_pal (1,572 bytes, Notak): the PAL copy of trail_projectile_update_l06
 * (src/levels/06_notak/trail_projectile_update.c) with its spin rate for 50 Hz: pi/25 per frame
 * instead of pi/30. Built with the v1.01 unit's flags (config/cflags.txt); its set-once `base`
 * local is allowed by the same owner ruling.
 */
#include "pvars/notak_trail_projectile.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/collision.h"
#include "structs/point_light.h"

extern short g_trail_active_timers[] __attribute__((sda));
extern short g_trail_alpha_timers[] __attribute__((sda));
extern char g_trail_vertex_buffer[];
extern Vec4 g_zero_vector_l06 __attribute__((sda));
extern CameraSystem g_camera_l06;
extern char *part_spawn_ground_effect(void *, int, float, float, unsigned int, int, int, void *, float, int);
extern CollisionHit g_collision_hit_l06;
extern PointLight g_point_lights_l06[];
extern int g_child_slot_light_ids[] __attribute__((sda));
extern int g_child_slot_used[];
extern int CollLine(void *, void *, int, void *, void *);
extern int coll_test_point(float, void *, int, void *);
extern int coll_sweep_from_object(void *, void *, int, int, int, int, float, float, float);
extern void part_emit_paired_spin(float *, int);
extern void projectile_draw_trails(char *);

/* Updates a flying projectile: it moves, leaves a twisting trail and bursts when it hits something (PAL: 50 Hz timings). */
void trail_projectile_update_l06_pal(Moby *moby) {
    float pos[4];
    NotakTrailProjectileVars *vars = moby->pvars;
    Moby *hit;
    float *impact_point;
    VoicePoolRow *sound_record;
    int snd, light_id, row, col;
    PointLight *light_slot;
    int free_trail, j, spin_sign;
    int trail_count = 6;
    typedef VecQuad Trail[6][4];
    float twist_sign;
    float spark_size;
    int i;
    int state_fading = 1;
    int type = moby->state;
    {
    if (type != 0) {
        if (type == state_fading) goto c1;
        goto def;
    }
    c0: {
        char collision[112];
        moby->rot[0] = FastAddRotations(moby->rot[0], PAL_SPEED(PER_SEC(DEG(360))));
        FastVecAdd(pos, moby->position, vars);
        make_hit_descriptor(collision, moby, 1, vars, vars->distance);
        *(unsigned short *)(collision + 0x1A) = (u16)moby->oclass;
        if (CollLine(moby->position, pos, 0, moby, collision) ||
            coll_test_point(0.3f, moby->position, 0, moby) || fast_dec_word_timer(&vars->life)) {
            hit = g_collision_hit_l06.moby;
            if (hit) {
                if (hit == vars->owner) goto update_position;
                if (hit->oclass != 0x4E)
                    coll_sweep_from_object(moby, moby->position, 0x10001, 0, 1, 0, 0.5f, vars->distance, 1.0f);
                impact_point = moby->position;
            } else {
                impact_point = g_collision_hit_l06.point.f;
            }
            part_emit_paired_spin(impact_point, 20);
            snd = vars->sound_slot;
            if (snd != -1) {
                sound_record = VOICE_ROW(snd);
                if ((char *)sound_record->voice.moby == moby && sound_record->voice.state) snd_stop_voice(snd);
            }
            vars->sound_slot = -1;
            moby_set_state(moby, 1, -1);
            return;
        }
    update_position:
        qcopy(moby->position, pos);
        goto def;
    }
    c1: {
        light_id = g_child_slot_light_ids[vars->trail_slot];
        if (light_id >= 0) {
            light_slot = &g_point_lights_l06[light_id];
            light_slot->radius -= PER_SEC(10);
            if (!(light_slot->radius <= 0)) return;
            gfx_free_point_light(g_child_slot_light_ids[vars->trail_slot]);
            g_child_slot_light_ids[vars->trail_slot] = -1;
            g_child_slot_used[vars->trail_slot] = 0;
            for (row = 0; row < 6; row++) {
                for (col = 1; col < 4; col++)
                    qzero_nc(&((VecQuad *)(g_trail_vertex_buffer + vars->trail_slot * 0x180 + (row << 6)))[col]);
            }
            DeleteMoby(moby);
            return;
        }
        g_child_slot_used[vars->trail_slot] = 0;
        DeleteMoby(moby);
        return;
    }
    }
def:
    qcopy(pos, moby->position);
    {
        free_trail = 0;
        if (!g_trail_active_timers[free_trail]) {
            next:
                free_trail++;
                while (free_trail < 6) {
                    if (!g_trail_active_timers[free_trail]) goto next;
                    break;
                }
        }
    }
    for (i = 0; i < trail_count; i++) {
        Vec4 velocity, axis;
        short *base = g_trail_active_timers; short *timer = &base[i];
        if (--*timer < 0) *timer = 0;
        *timer = 2;
        g_trail_alpha_timers[i] = 64;
        part_spawn_random_direction_effect(velocity.f, 0.2f, 0.2f);
        if (FastVecLength(velocity.f) > 0.2f) vec_scale_to_length(velocity.f, velocity.f, 0.2f);
        qcopy(&((Trail *)g_trail_vertex_buffer)[vars->trail_slot][i][0], pos);
        twist_sign = 1.0f;
        for (j = 1; j < 4; j++) {
            float *prev = (float *)(&((Trail *)g_trail_vertex_buffer)[vars->trail_slot][i][j - 1]);
            FastVecSub(axis.f, prev, g_camera_l06.pos);
            math_apply_axis_rotation_to_quat(velocity.f, velocity.f, axis.f, math_random_float_range(DEG(10), DEG(45)) * twist_sign);
            twist_sign = -twist_sign;
            FastVecAdd(&((Trail *)g_trail_vertex_buffer)[vars->trail_slot][i][j], &((Trail *)g_trail_vertex_buffer)[vars->trail_slot][i][j - 1], velocity.f);
        }
    }
    if (!math_random_int_below(2)) {
        spark_size = math_random_float_range(0.2f, 0.9f);
        spin_sign = math_random_int_below(2);
        if (!spin_sign) spin_sign--;
        part_spawn_ground_effect(moby->position, 2, spark_size * 0.1f, spark_size, 0x7F7F2020, 0, spin_sign, &g_zero_vector_l06, 0, 0);
        part_spawn_ground_effect(moby->position, 2, spark_size * 0.07f, spark_size * 0.7f, 0x7F7F7F7F, 1, -spin_sign, &g_zero_vector_l06, 0, 0);
    }
    if (!snd_is_voice_playing_for_owner(moby, vars->sound_slot))
        vars->sound_slot = snd_play_from_class_bank(7, 4, moby, vars->owner->oclass);
    gfx_add_draw_callback_third(projectile_draw_trails, moby);
}
