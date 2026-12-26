#include "include_asm.h"
#include "common.h"
#include "pvars/path_walker.h"
#include "structs/moby.h"

/* In its own unit: level 00's copy calls func_L00_003BAAD0 where the boot calls
   func_003181E0, so that callee must stay an external here. */

#ifndef RAC2_T_STATE_001B5200
#define RAC2_T_STATE_001B5200
typedef struct {
    char pad_000[0x140];
    float pos[3];
} State;
#endif

extern State g_active_camera;
extern short *g_moby_group_lists[];
extern u8 *g_moby_pool_start MACRO_ADDR;
extern int g_moby_group_count MACRO_ADDR;
extern int FloatToInt(float);
extern float math_random_signed_float_range(float, float);
extern void moby_set_controller_speed_limits(void *, float, float, float, float);
extern int math_random_int_below(int);
extern void moby_set_state(void *, int, int);
extern void anim_start_blended(void *, int, int, int);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object(void *, void *, int);
extern int moby_count_group_not_in_state(int, int);
extern int weapon_select_aim_target(void *, int, void *, float, float, int);
extern void flyer_alert_group_on_death(void *);
extern void flyer_alert_group(void *);

/* Sets up the enemy on its first frame, then checks its health each frame. Returns 1 when it has died. */
int flyer_init_check_death(Moby *self)
{
    PathWalkerVars *data = self->pvars;
    int result, dead;
    short *p;
    Moby *other;
    if (self->state == 0) {
        (s8)self->unk_7E |= 1;
        data->blocks.move = &data->move.radius;
        data->unk_28C = self->position[2];
        self->scale *= 0.75f;
        data->voice = -1;
        data->info.look_range = FloatToInt(10.0f);
        data->info.look_height = FloatToInt(8.0f);
        if (data->turn_speed == -1.0f)
            data->turn_speed = 0.01745329424738884f * math_random_signed_float_range(25.0f, 100.0f);
        else
            data->turn_speed *= 0.01745329424738884f;
        self->update_dist = 48;
        data->move.speed = data->walk_speed * 0.01666666753590107f;
        /* The -1 bytes between 0x9C and 0x110 keep the 0.85..25.13 constants live one
           insn longer than 0.4 before local-alloc, which gives retail's $f3..$f7. */
        data->reaction.state = 11;
        data->reaction.speed = 0.10000000894069672f;
        data->reaction.rise_speed = 0.06666667014360428f;
        data->reaction.gravity = 0.004166666883975267f;
        data->reaction.fall_gravity = 0.008333333767950535f;
        data->reaction.drag = 0.004166666883975267f;
        data->reaction.bounce = 0.4f;
        data->reaction.small_top_time = -1; data->reaction.small_land_time = -1; data->reaction.big_top_time = -1; data->reaction.big_land_time = -1; data->reaction.death_top_time = -1; data->reaction.death_land_time = -1;
        data->move.radius = 0.85f;
        data->move.max_step_up = 0.75f;
        data->move.max_slope = 1.134464144706726f;
        data->move.walk_angle = 25.13274383544922f;
        data->path_point = 1;
        data->reaction.behavior = 3;
        data->reaction.small_anim = 0; data->reaction.big_anim = 0; data->reaction.death_anim = 0; data->reaction.tumble_anim = 0;
        data->reaction.radius = 0.5f; data->reaction.height = 0.5f;
        data->reaction.no_motion = 1;
        *(s32 *)&data->move.clearance = 0;
        data->move.max_step_down = 0.5f;
        *(s32 *)&data->move.gravity = 0;
        data->move.flags |= 0x10;
        moby_set_controller_speed_limits(self, 0.006666666828095913f, 0.06666667014360428f, 0.8377581834793091f, 0.8377581834793091f);
        qcopy(data->home, self->position);
        data->info.weight = 3; data->info.morph = 1;
        data->unk_210 = 1.0f;
        data->unk_21C = 5.0f;
        data->unk_220 = 10.0f;
        data->hit_damage = (unsigned char)*(char *)&data->info.damage;
        data->info.aim_height -= 0.5f;
        data->idle_frames = math_random_int_below(10);
        moby_set_state(self, 2, 0);
        if (self->next_seq) anim_start_blended(self, 0, 0, 0);
    }
    if (self->in_view && fast_vec_dist(self->position, g_active_camera.pos) < 48.0f) {
        moby_update_ground_check(self); self->shadow_range = 45;
    }
    dead = (unsigned char)*(char *)&data->info.morph == 2;
    result = moby_apply_damage_to_object(self, &data->reaction.fade.timer, 0);
    if (result || dead) {
        flyer_alert_group(self);
        if (result == 4 || result == 5 || dead) {
            if ((unsigned char)(s8)self->group <= g_moby_group_count && moby_count_group_not_in_state((unsigned char)(s8)self->group, -1) >= 2) {
                p = g_moby_group_lists[(unsigned char)(s8)self->group];
                do {
                    other = g_moby_pool_start + ((*p & 0x7FFF) << 8);
                    if (other->oclass == 0x99C /* moby class 2460 */) {
                        char *otherData = other->pvars;
                        if (!*(int *)(otherData + 0x2AC)) {
                            *(int *)(otherData + 0x2AC) = 1;
                            break;
                        }
                    }
                } while (*p++ >= 0);
            }
        }
    }
    if (dead) { flyer_alert_group_on_death(self); return 1; }
    data->sees_target = weapon_select_aim_target(self, data->aim_target, 0, data->force_268, 10.0f, 0);
    data->sees_target_2 = weapon_select_aim_target(self, data->aim_target_2, 0, data->force_26C, 10.0f, 0);
    return 0;
}
