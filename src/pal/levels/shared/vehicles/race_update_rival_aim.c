#include "names.h"
/* race_update_rival_aim_pal, the PAL copy of race_update_rival_aim: the same C, where rename homing_rocket_spawn becomes homing_rocket_spawn_pal; lit 0.010000001f becomes 0.008333334f. */
#include "common.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "pvars/hoverbike_racer.h"
#include "pvars/enemy_hoverbike.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "structs/pad.h"
#include "game/hero.h"
#include "globals/race_challenge_entry.h"

typedef float Vector[4] __attribute__((aligned(16)));

extern RaceChallengeEntry g_race_challenge_table[];
extern int g_current_race_index __attribute__((sda));
extern int g_race_aim_lost_state __attribute__((sda));
extern PadState g_pad_state;
extern CameraSystem g_camera_l04;
extern void level_clear_leftover_flag(void *);
/* The EE passes the float arguments in their own registers; listing the 0x22 ahead of the 0.0f
   keeps both banks in order and gives retail's argument setup. */
extern void hud_add_moby_marker(void *, unsigned int, float, void *, int, float, int, float, int);
extern unsigned char *homing_rocket_spawn_pal(unsigned char *, float *, unsigned char *, float, float, float, float, float);

/* "Racers attack Ratchet": a rival that is 1 to 15 units behind the bike aims at it. A mark on the bike goes from green
   to red. Each quick flick of the stick or the direction buttons moves the mark to the side; far enough and the rival
   gives up. After 41 frames without a flick a homing rocket comes from behind. */
void race_update_rival_aim_pal(Moby *self, HoverbikeRacerVars *s)
{
    Vector offset;
    Vector delta;
    Vector point;
    Vec4 rest;
    int limit;
    float ahead, stick, turn, spin, lean;

    if (!(g_race_challenge_table[g_current_race_index].flags & RACE_RIVALS_ATTACK)) {
        return;
    }
    limit = 750;
    if (g_current_race_index == 4) {
        limit = 500;
    }
    if (s->can_be_aimed_at != 0 && limit < s->frames_since_aim) {
        ahead = s->race_distance - ((EnemyHoverbikeVars *)s->next_aimer->pvars)->race_distance;
        if (1.0f < ahead && ahead < 15.0f) {
            if (s->aim_state == 0 && math_fabs(s->marker_angle) < (PI / 2) && s->is_airborne == 0
                && s->has_shield == 0) {
                s->route_point[0] = 0.0f;
                s->unk_754 = 0;
                s->aim_frames = 0;
                s->flick_angle = -999.0f;
                s->aim_state = 1;
                s->aimer = s->next_aimer;
                if (math_random_float_range(s->route_point[0], 1.0f) < 0.5f) {
                    s->route_point[1] = -0.5f;
                } else {
                    s->route_point[1] = 0.5f;
                }
            }
        }
        s->can_be_aimed_at = 0;
        s->flick_frames = -1;
        s->late_flicks = 0;
    }
    s->frames_since_aim++;
    if (s->aim_state != 1) {
        return;
    }
    FastVecSub(delta, self->position, s->aimer->position);
    ahead = s->race_distance - ((EnemyHoverbikeVars *)s->aimer->pvars)->race_distance;
    if (s->aim_frames < 4
        && (ahead < 0.1f || FastVecDot(delta, delta) > 500.0f || math_fabs(s->route_point[1]) > 0.55f)) {
        if (math_fabs(s->route_point[1]) > 0.55f) {
            g_race_aim_lost_state = 4;
        }
        s->aim_state = 0;
        return;
    }
    stick = pad_read_float_history(1);
    if (s->flick_frames == -1 && (0.9f < stick || (stick < 0.4f && (g_pad_state.raw_pressed & PAD_DIRECTIONS)))) {
        if (s->flick_angle == -999.0f) {
            if (0.9f < stick) {
                s->flick_angle = ReadPadFloatHistory(1);
                s->flicks_with_pad = 0;
            } else {
                unsigned int pressed = g_pad_state.raw_held;

                if (pressed & PAD_UP) {
                    s->flick_angle = -(PI / 2);
                } else if (pressed & PAD_DOWN) {
                    s->flick_angle = (PI / 2);
                } else if (pressed & PAD_LEFT) {
                    s->flick_angle = PI;
                } else {
                    s->flick_angle = 0.0f;
                }
                s->flicks_with_pad = 1;
            }
        }
        s->flick_frames = 0;
    }
    if (s->flick_frames >= 0) {
        unsigned int held;

        s->flick_frames++;
        held = g_pad_state.raw_held;
        if (held & PAD_UP) {
            stick = -(PI / 2);
        } else if (held & PAD_DOWN) {
            stick = (PI / 2);
        } else if (held & PAD_LEFT) {
            stick = PI;
        } else if (held & PAD_RIGHT) {
            stick = 0.0f;
        } else if (s->flicks_with_pad == 0) {
            stick = ReadPadFloatHistory(1);
        }
        turn = FastDiffRots(s->flick_angle, stick);
        if (s->flicks_with_pad != 0 ? 1.3f < turn : 2.0f < turn) {
            s->flick_angle = stick;
            if (s->aim_frames >= 4) {
                if (s->late_flicks == 0) {
                    if (math_random_float_range(0.0f, 1.0f) < 0.5f) {
                        s->late_flicks = 2;
                    } else {
                        s->late_flicks = 1;
                    }
                } else {
                    s->late_flicks += 2;
                }
            } else {
                turn = math_fabs(s->route_point[0]);
                if (s->flicks_with_pad != 0) {
                    spin = turn + 0.55f;
                } else {
                    spin = turn + 0.4f;
                }
                lean = spin;
                if (s->flick_frames < 12) {
                    lean += 0.1f;
                }
                s->route_point[0] = lean;
                if (math_fabs(lean) < 0.55f
                    && (g_pad_state.analog[2] < 0.0f || (g_pad_state.raw_held & PAD_LEFT))) {
                    s->route_point[0] = -s->route_point[0];
                }
            }
            s->flick_frames = -1;
        }
        if (s->aim_frames >= 4) {
            limit = s->flicks_with_pad != 0 ? 12 : 8;
        } else {
            limit = s->flicks_with_pad != 0 ? 29 : 25;
        }
        if (limit < s->flick_frames) {
            s->flick_frames = -1;
        }
    }
    ApproachValue(s->route_point, 0.0f, PAL_SPEED(PER_SEC_SQ(30)));
    if (s->route_point[0] != 0.0f) {
        ApproachValue(&s->route_point[1], s->route_point[0], PAL_SPEED(PER_SEC_SQ(114)));
    } else {
        ApproachValue(&s->route_point[1], s->route_point[0], PAL_SPEED(PER_SEC_SQ(30)));
    }
    if (s->aim_frames >= 34) {
        float yaw, pitch;

        rest.q = 0;
        rest.f[0] = -5.0f;
        rest.f[2] = 3.5f;
        offset[1] = math_random_float_range(-0.75f, 0.75f);
        if (math_random_float_range(0.0f, 1.0f) < 0.5f) {
            offset[1] -= 2.0f;
        } else {
            offset[1] += 2.0f;
        }
        matrix_mul_vec3(point, rest.f, self->rot_rows);
        FastVecAdd(point, point, self->position);
        yaw = fast_arc_tan(self->position[0] - point[0], self->position[1] - point[1]);
        pitch = -fast_arc_tan(vec_distance_xy(point, self->position), self->position[2] - point[2]);
        homing_rocket_spawn_pal(s->aimer, point, self, yaw, pitch, 0.0f, yaw, pitch);
        s->aim_state = 2;
    }
    FastVecScale(offset, g_camera_l04.matrix[1], s->route_point[1]);
    FastVecAdd(offset, offset, self->position);
    level_clear_leftover_flag(self);
    {
        int frames = s->aim_frames;

        if (frames < 8) {
            stick = (float)frames * 0.125f;
            if (1.0f < stick) stick = 1.0f;
            if (stick < 0.0f) stick = 0.0f;
            limit = FastTweenColor(0x500FFF0F, 0x500000EE, stick);
        } else if (frames < 17) {
            stick = (float)(frames - 8) * 0.125f;
            if (1.0f < stick) stick = 1.0f;
            if (stick < 0.0f) stick = 0.0f;
            limit = FastTweenColor(0x500000EE, 0x800000FF, stick);
        } else if (frames < 25) {
            stick = (float)(frames - 17) * 0.125f;
            if (1.0f < stick) stick = 1.0f;
            if (stick < 0.0f) stick = 0.0f;
            limit = FastTweenColor(0x800000FF, 0x50000033, stick);
        } else if (frames < 34) {
            stick = (float)(frames - 25) * 0.125f;
            if (1.0f < stick) stick = 1.0f;
            if (stick < 0.0f) stick = 0.0f;
            limit = FastTweenColor(0x50000033, 0x800000FF, stick);
        } else {
            limit = 0x800000FF;
        }
        hud_add_moby_marker(self, limit, 2.0f, offset, 0x22, 0.0f, -1, 90.0f, 4);
    }
    if (s->route_point[1] == 0.0f && s->route_point[0] == 0.0f) {
        s->aim_frames++;
    } else {
        s->aim_frames = 0;
    }
    s->frames_since_aim = 0;
}
