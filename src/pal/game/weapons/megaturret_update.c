#include "common.h"
#include "pal_units.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/particles.h"
#include "game/collision.h"
#include "game/hero.h"
#include "game/audio.h"
#include "game/animation.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/gameplay.h"
#include "moby_classes.h"
#include "globals/megaturret_list.h"
#include "pvars/megaturret.h"

#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/moby.h"


typedef struct { Vec4f from,to,velocity; Moby *object; int *filter; int mode; float radius,step,scale; int zero48,zero4c,flag; int surface; int flag58; float epsilon; } Sweep;

extern int g_megaturret_slot_counter;
extern float g_megaturret_speed __attribute__((sda)), g_megaturret_sweep_step __attribute__((sda));
extern Moby *g_turret_target_moby;
extern int g_ripple_surfaces __attribute__((sda));
extern int g_ripple_surface_count;
extern MegaturretList g_megaturret_list;
extern Moby *g_megaturret_ride_mobys[];
extern Vec3f g_megaturret_ride_offsets[];
extern void megaturret_find_target(void *),megaturret_aim_at_target(void *),megaturret_fire_shot_pal(void *);
extern void megaturret_update_fall_pal(void *),projectile_apply_random_push_2_pal(void *);
extern void part_spawn_explosion_with_sparks_pal(void *,void *,int,float,float);
extern void projectile_check_hit_break_2(void *),moby_follow_attached_motion_2(void *),projectile_draw_effects_2(void *);

/* The state machine of an object fired at a surface: flies and sweeps for a hit, sticks or
   bursts on what it hit, then follows what it stuck to until it is destroyed. */
void megaturret_update_pal(Moby *self)
{
    Vec4f old_pos;
    int filter[2];
    Vec4f direction, velocity, quaternion, axis;
    float matrix[12];
    Sweep sweep;
    Vec4f relative;
    float inverse[16];
    MegaturretVars *vars = self->pvars;
    Moby *hit;
    float angle;
    int hit_result, slot_counter;

    switch (self->state) {
    case 0:
        self->state = MEGATURRET_IS_THROWN;
        slot_counter = g_megaturret_slot_counter;
        vars->ride_slot = slot_counter;
        g_megaturret_slot_counter = (slot_counter + 1) % 100;
        self->collision = 0;
        /* fall through */
    case MEGATURRET_IS_THROWN:
        moby_get_facing_direction((Vec4f *)self->position, &direction);
        vec_scale_to_length(&velocity, self->rot_rows[2], 1.0f);
        FastVecCross(&axis, &velocity, &direction);
        angle = FastVecDot(&velocity, &direction) / 2.0f;
        FastVecScale(&quaternion, &axis, FastSin(angle));
        quaternion.w = FastCos(angle);
        quaternion_to_rotation_basis(&quaternion, matrix);
        multiply_matrix3x3(((float *)self->rot_rows[0]), matrix, ((float *)self->rot_rows[0]));
        qcopy(&old_pos, (Vec4f *)self->position);
        FastVecAdd((Vec4f *)self->position, (Vec4f *)self->position, vars);
        part_steer_effect_direction(vars->flight_effect, vars, 0);
        vec_add_object_direction_scaled((Vec4f *)self->position, vars, g_megaturret_speed * PAL_ACCEL(PER_SEC_SQ(1)));
        vec_transform_or_copy((Vec4f *)self->position, (Vec4f *)self->position);
        filter[0] = 0;
        filter[1] = 0xc5a;
        qcopy(&sweep.from, &old_pos);
        qcopy(&sweep.to, (Vec4f *)self->position);
        qcopy(&sweep.velocity, vars);
        sweep.object = self;
        sweep.filter = filter;
        sweep.mode = 2;
        sweep.radius = 0.13f;
        sweep.step = g_megaturret_sweep_step;
        sweep.scale = PER_SEC_SQ(2000);
        sweep.zero48 = 0;
        sweep.zero4c = 0;
        sweep.flag = 1;
        sweep.flag58 = 1;
        sweep.epsilon = 0.0962f;
        hit_result = CollideSweptSphere(&sweep);
        qcopy((Vec4f *)self->position, &sweep.to);
        qcopy(vars, &sweep.velocity);
        if (hit_result != 2)
            break;
        hit = sweep.object;
        if (!hit || (hit->oclass != MOBY_CLASS_DECOY && hit->oclass != MOBY_CLASS_MINITURRET && hit->oclass != MOBY_CLASS_MEGATURRET)) {
            qzero_nc(vars);
            vars->attached = hit;
            if (hit) {
                vars->last_x = hit->position[0];
                vars->last_y = hit->position[1];
                vars->last_z = hit->position[2];
            }
            hit_result = weapon_get_group(sweep.surface);
            if (hit_result == 2) {
                vars->velocity[2] = -0.030000001f;
                self->state = MEGATURRET_SINKS;
                if (!sweep.surface) {
                    RippleDisturb(g_ripple_surfaces, g_ripple_surface_count, 1, self->position[0], self->position[1], 0.5f, -0.35f);
                    hit = moby_spawn_scaled_effect((Vec4f *)self->position, 2.0f);
                    if (hit)
                        hit->alpha = 0x70;
                }
            } else if (hit_result == 1) {
                self->state = MEGATURRET_EXPLODES;
            } else {
                vars->list_slot = slot_list_add(&g_megaturret_list, self);
                projectile_cleanup_table_2();
                if (g_megaturret_list.active[vars->list_slot]) {
                    self->state = MEGATURRET_OPENS;
                    snd_play_from_class_bank(1, 0, self, MOBY_CLASS_MEGATURRET);
                    anim_start_blended_with_flags(self, 1, 0, 0, 0);
                } else {
                    self->state = MEGATURRET_WAITS;
                }
            }
            effect_slot_free(vars->flight_effect);
            g_megaturret_ride_mobys[vars->ride_slot] = g_turret_target_moby;
            if (g_turret_target_moby) {
                FastVecSub(&relative, (Vec4f *)self->position, (Vec4f *)g_turret_target_moby->position);
                matrix_from_basis_rows(inverse, ((float *)g_megaturret_ride_mobys[vars->ride_slot]->rot_rows[0]));
                transform_vector(&relative, &relative, inverse);
                {
                    /* Set twice, so alias analysis keeps the row's stores in order with the stack. */
                    int row = vars->ride_slot * 12;

                    row += (int)g_megaturret_ride_offsets;
                    ((float *)row)[0] = relative.x;
                    ((float *)row)[1] = relative.y;
                    ((float *)row)[2] = relative.z;
                }
            }
            self->collision = self->pclass->collision;
        } else {
            FastVecScale(vars, vars, 1.1f);
        }
        break;
    case MEGATURRET_OPENS:
        if (moby_get_anim_value(self) >= 6.5f) {
            anim_start_blended_with_flags(self, 2, 0, 0, 0);
            self->state = MEGATURRET_LOOKS_FOR_TARGET;
        }
        break;
    case MEGATURRET_LOOKS_FOR_TARGET:
        megaturret_find_target(self);
        goto attachment;
    case MEGATURRET_SHOOTS:
        megaturret_aim_at_target(self);
        megaturret_fire_shot_pal(self);
    attachment: {
        Moby *attached = vars->attached;

        if (attached) {
            if (attached->state != MOBY_FREE) {
                if (attached->state != MOBY_DELETED)
                    break;
            }
            self->collision = 0;
            vars->flight_effect = part_alloc_effect_slot(self, 0, 1.0f, 1.0f, 1.0f);
            self->state = MEGATURRET_IS_THROWN;
            vars->attached = 0;
        }
    }
        break;
    case MEGATURRET_CLOSES:
        if (moby_get_anim_value(self) <= 1.0f) {
            anim_start_blended_with_flags(self, 0, 0, 0, 0);
            self->anim_speed = 1.0f;
            self->state = MEGATURRET_WAITS;
        }
        break;
    case MEGATURRET_WAITS:
        if (g_megaturret_list.active[vars->list_slot]) {
            self->state = MEGATURRET_OPENS;
            snd_play_from_class_bank(1, 0, self, MOBY_CLASS_MEGATURRET);
            anim_start_blended_with_flags(self, 1, 0, 0, 0);
            vars->target_slot = slot_alloc_for_object(self, 0);
        }
        break;
    case MEGATURRET_SINKS:
        megaturret_update_fall_pal(self);
        projectile_apply_random_push_2_pal(self);
        break;
    case MEGATURRET_EXPLODES:
        snd_play_from_class_bank(3, 0, self, MOBY_CLASS_MEGATURRET);
        part_spawn_explosion_with_sparks_pal(self, (Vec4f *)self->position, -1, 0.5f, 13.0f);
        self->state = MEGATURRET_IS_GONE;
        self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        break;
    case MEGATURRET_IS_GONE: {
        int invalid = -1;

        if (vars->target_slot != invalid)
            manipulator_free(vars->target_slot);
        if (vars->list_slot != invalid)
            slot_list_remove(&g_megaturret_list, vars->list_slot);
        DeleteMoby(self);
        return;
    }
    }
    if (self->state >= MEGATURRET_OPENS && g_megaturret_ride_mobys[vars->ride_slot]) {
        /* Set twice, as above. */
        int row = vars->ride_slot * 12;

        row += (int)g_megaturret_ride_offsets;
        direction.x = ((float *)row)[0];
        direction.y = ((float *)row)[1];
        direction.z = ((float *)row)[2];
        direction.w = 0;
        matrix_mul_vec3(&direction, &direction, ((float *)g_megaturret_ride_mobys[vars->ride_slot]->rot_rows[0]));
        FastVecAdd((Vec4f *)self->position, (Vec4f *)g_megaturret_ride_mobys[vars->ride_slot]->position, &direction);
    }
    if (self->state == MEGATURRET_LOOKS_FOR_TARGET || self->state == MEGATURRET_SHOOTS)
        part_advance_grow_effect_2(self);
    fast_dec_float_timer(&vars->recoil);
    if (fast_dec_word_timer(&vars->life_timer) || g_hero.state.current == HERO_STATE_STAND_STILL)
        if (self->state != MEGATURRET_IS_GONE)
            self->state = MEGATURRET_EXPLODES;
    if (self->state == MEGATURRET_LOOKS_FOR_TARGET || self->state == MEGATURRET_SHOOTS) {
        projectile_check_hit_break_2(self);
        if (!g_megaturret_list.active[vars->list_slot]) {
            anim_start_blended_with_flags(self, 1, 11, 0, 0);
            self->state = MEGATURRET_CLOSES;
            self->anim_speed = -1.0f;
            manipulator_free(vars->target_slot);
            vars->target_slot = -1;
            vars->trigger = 1;
            vars->recoil_frames = 0;
            vars->burst_frames = 0;
            vars->target = 0;
            qcopy(vars->next, vars->initial);
            qcopy(vars->barrel_offset, vars->initial);
        }
    }
    if (self->state < MEGATURRET_EXPLODES && vars->attached)
        moby_follow_attached_motion_2(self);
    gfx_register_overlay_draw_callback(projectile_draw_effects_2, self);
}
