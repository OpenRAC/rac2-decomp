#include "common.h"
#include "pal_units.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "structs/camera.h"
/* flyer_init_check_death_pal, the PAL copy of flyer_init_check_death: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename moby_apply_damage_to_object becomes moby_apply_damage_to_object_pal; rename flyer_alert_group_on_death becomes flyer_alert_group_on_death_pal. */
#include "pvars/path_walker.h"
#include "structs/moby.h"

/* In its own unit: level 00's copy calls heavy_lancer_update where the boot calls
   flyer_alert_group_on_death_pal, so that callee must stay an external here. */

#ifndef RAC2_T_STATE_001B5200
#define RAC2_T_STATE_001B5200
#endif

extern CameraSystem g_active_camera;
extern short *g_moby_group_lists[];
extern u8 *g_moby_pool_start MACRO_ADDR;
extern int g_moby_group_count MACRO_ADDR;
extern void anim_start_blended_pal(void *, int, int, int);
extern int moby_apply_damage_to_object_pal(void *, void *, int);
extern int weapon_select_aim_target(void *, int, void *, float, float, int);
extern void flyer_alert_group_on_death_pal(void *);

/* Sets up a flying enemy on its first frame, then checks its health: on death it alerts its group, hands its role to a group mate and returns 1 (PAL: 50 Hz timings). */
int flyer_init_check_death_pal(Moby *self)
{
    PathWalkerVars *data = self->pvars;
    int result, is_dead;
    short *list;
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
        data->move.speed = data->walk_speed * PAL_SPEED(PER_SEC(1));
        /* The -1 bytes between 0x9C and 0x110 keep the 0.85..25.13 constants live one
           insn longer than 0.4 before local-alloc, which gives retail's $f3..$f7. */
        data->reaction.state = 11;
        data->reaction.speed = 0.120000005f;
        data->reaction.rise_speed = PAL_SPEED(PER_SEC(4));
        data->reaction.gravity = 0.006f;
        data->reaction.fall_gravity = 0.012f;
        data->reaction.drag = 0.006f;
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
        moby_set_controller_speed_limits(self, PAL_ACCEL(0.006666667f), PAL_SPEED(PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(2880))), PAL_SPEED(PER_SEC(DEG(2880))));
        qcopy(data->home, self->position);
        data->info.weight = 3; data->info.morph = 1;
        data->unk_210 = 1.0f;
        data->unk_21C = 5.0f;
        data->unk_220 = 10.0f;
        data->hit_damage = (unsigned char)data->info.damage;
        data->info.aim_height -= 0.5f;
        data->idle_frames = math_random_int_below(10);
        moby_set_state(self, 2, 0);
        if (self->next_seq) anim_start_blended_pal(self, 0, 0, 0);
    }
    if (self->in_view && fast_vec_dist(self->position, g_active_camera.pos) < 48.0f) {
        moby_update_ground_check(self); self->shadow_range = 45;
    }
    is_dead = (unsigned char)data->info.morph == 2;
    result = moby_apply_damage_to_object_pal(self, &data->reaction.fade.timer, 0);
    if (result || is_dead) {
        flyer_alert_group(self);
        if (result == 4 || result == 5 || is_dead) {
            if ((unsigned char)(s8)self->group <= g_moby_group_count && moby_count_group_not_in_state((unsigned char)(s8)self->group, -1) >= 2) {
                list = g_moby_group_lists[(unsigned char)(s8)self->group];
                do {
                    other = g_moby_pool_start + ((*list & 0x7FFF) << 8);
                    if (other->oclass == 0x99C) {
                        PathWalkerVars *other_data = other->pvars;
                        if (!other_data->can_attack) {
                            other_data->can_attack = 1;
                            break;
                        }
                    }
                } while (*list++ >= 0);
            }
        }
    }
    if (is_dead) { flyer_alert_group_on_death_pal(self); return 1; }
    data->sees_target = weapon_select_aim_target(self, data->aim_target, 0, data->force_268, 10.0f, 0);
    data->sees_target_2 = weapon_select_aim_target(self, data->aim_target_2, 0, data->force_26C, 10.0f, 0);
    return 0;
}
