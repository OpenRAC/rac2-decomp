#include "common.h"
#include "units.h"
#include "pvars/path_walker.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "structs/camera.h"

/* In its own unit: level 00's copy calls heavy_lancer_update where the boot calls
   flyer_alert_group_on_death, so that callee must stay an external here. */

#ifndef RAC2_T_STATE_001B5200
#define RAC2_T_STATE_001B5200
#endif

extern CameraSystem g_active_camera;
extern short *g_moby_group_lists[];
extern u8 *g_moby_pool_start MACRO_ADDR;
extern int g_moby_group_count MACRO_ADDR;
extern int weapon_select_aim_target(void *, int, float, float, void *, int);
extern void flyer_alert_group_on_death(void *);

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
            data->turn_speed = DEG(1) * math_random_signed_float_range(25.0f, 100.0f);
        else
            data->turn_speed *= DEG(1);
        self->update_dist = 48;
        data->move.speed = data->walk_speed * PER_SEC(1);
        /* The -1 bytes between 0x9C and 0x110 keep the 0.85..25.13 constants live one
           insn longer than 0.4 before local-alloc, which gives retail's $f3..$f7. */
        data->reaction.state = 11;
        data->reaction.speed = PER_SEC(6);
        data->reaction.rise_speed = PER_SEC(4);
        data->reaction.gravity = PER_SEC_SQ(15);
        data->reaction.fall_gravity = PER_SEC_SQ(30);
        data->reaction.drag = PER_SEC_SQ(15);
        data->reaction.bounce = 0.4f;
        data->reaction.small_top_time = -1; data->reaction.small_land_time = -1; data->reaction.big_top_time = -1; data->reaction.big_land_time = -1; data->reaction.death_top_time = -1; data->reaction.death_land_time = -1;
        data->move.radius = 0.85f;
        data->move.max_step_up = 0.75f;
        data->move.max_slope = DEG(65);
        data->move.walk_angle = DEG(1440);
        data->path_point = 1;
        data->reaction.behavior = 3;
        data->reaction.small_anim = 0; data->reaction.big_anim = 0; data->reaction.death_anim = 0; data->reaction.tumble_anim = 0;
        data->reaction.radius = 0.5f; data->reaction.height = 0.5f;
        data->reaction.no_motion = 1;
        data->move.clearance = 0;
        data->move.max_step_down = 0.5f;
        data->move.gravity = 0;
        data->move.flags |= 0x10;
        moby_set_controller_speed_limits(self, 0.006666667f, PER_SEC(4), PER_SEC(DEG(2880)), PER_SEC(DEG(2880)));
        qcopy(data->home, self->position);
        data->info.weight = 3; data->info.morph = 1;
        data->unk_210 = 1.0f;
        data->unk_21C = 5.0f;
        data->unk_220 = 10.0f;
        data->hit_damage = (unsigned char)data->info.damage;
        data->info.aim_height -= 0.5f;
        data->idle_frames = math_random_int_below(10);
        moby_set_state(self, 2, 0);
        if (self->next_seq) anim_start_blended(self, 0, 0, 0);
    }
    if (self->in_view && fast_vec_dist(self->position, g_active_camera.pos) < 48.0f) {
        moby_update_ground_check(self); self->shadow_range = 45;
    }
    dead = (unsigned char)data->info.morph == 2;
    result = moby_apply_damage_to_object(self, &data->reaction.fade.timer, 0);
    if (result || dead) {
        flyer_alert_group(self);
        if (result == 4 || result == 5 || dead) {
            if ((unsigned char)(s8)self->group <= g_moby_group_count && moby_count_group_not_in_state((unsigned char)(s8)self->group, -1) >= 2) {
                p = g_moby_group_lists[(unsigned char)(s8)self->group];
                do {
                    other = g_moby_pool_start + ((*p & 0x7FFF) << 8);
                    if (other->oclass == 0x99C /* moby class 2460 */) {
                        PathWalkerVars *otherData = other->pvars;
                        if (!otherData->can_attack) {
                            otherData->can_attack = 1;
                            break;
                        }
                    }
                } while (*p++ >= 0);
            }
        }
    }
    if (dead) { flyer_alert_group_on_death(self); return 1; }
    data->sees_target = weapon_select_aim_target(self, data->aim_target, data->force_268, 10.0f, 0, 0);
    data->sees_target_2 = weapon_select_aim_target(self, data->aim_target_2, data->force_26C, 10.0f, 0, 0);
    return 0;
}
