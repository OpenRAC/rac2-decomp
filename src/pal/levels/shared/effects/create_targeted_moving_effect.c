#include "common.h"
#include "moby_classes.h"
#include "units.h"

#include "pvars/lancer.h"
#include "structs/moby.h"
#include "pvars/homing_missile.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/save.h"
#include "game/render.h"

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ u8 pad_14[0xA];
    /* 0x1E */ u16 unk_1E;
} CreateTargetedMovingEffectData;

extern struct E2Player { char p[0x760]; float v[4]; char p2[0x1500-0x770]; int flag; char p3[0x24ec-0x1504]; short mode; } g_moving_effect_hero_state NOT_SDA;
extern unsigned char g_moving_effect_weapon_id NOT_SDA;
extern struct E2Weapon { char p[0x50]; float speed; char p2[224-0x54]; } g_moving_effect_weapon_table[] NOT_SDA;
extern void moby_update_pulsating_scale(char *);
extern int g_moving_effect_next_slot SDATA(ref_L00_003E2180_17);
extern float g_glowing_trail_scroll SDATA(D_L00_001B05B4);
extern int part_alloc_effect_slot(char *, float, float, float, int);
extern void glowing_trail_update(void);

/* Creates a moving effect aimed at a target or along the player direction. */
char *CreateTargetedMovingEffect_pal(char *pos, Moby *parent, Moby *target, float scale)
{
    float point[4], offset[4];
    Moby *object = CreateMoby(MOBY_CLASS_HOMING_MISSILE);
    HomingMissileVars *vars;
    CreateTargetedMovingEffectData *data;
    float speed, lifetime;
    int valid, count;
    if (object) {
        vars = object->pvars;
        object->update_dist = 255;
        object->flags = MOBY_OWN_MATRIX;
        object->draw_dist = 255;
        object->in_view = 1;
        object->parent = parent;
        object->state = 0;
        vars->range = scale;
        speed = ((struct E2Weapon *)((char *)g_moving_effect_weapon_table + g_moving_effect_weapon_id * 224))->speed * (0.020000001f);
        if (g_moving_effect_hero_state.mode == 1) {
            vec_scale_to_length(vars->velocity, parent->rot_rows[1], -speed);
        } else if (target) {
            qcopy(point, target->position);
            data = moby_get_target_info(target);
            if (data) {
                gravity_get_up_direction(target->position, offset, 1);
                FastVecScale(offset, offset, data->unk_10);
                FastVecAdd(point, point, offset);
            }
            FastVecSub(vars->velocity, point, pos);
            vec_scale_to_length(vars->velocity, vars->velocity, speed);
        } else if (g_moving_effect_hero_state.flag) {
            math_compute_aim_direction(vars->velocity, pos, speed, 30.0f, DEG(20));
        } else {
            vec_scale_to_length(vars->velocity, g_moving_effect_hero_state.v, speed);
        }
        qcopy(object->position, pos);
        vars->velocity[3] = speed;
        moby_update_pulsating_scale(object);
        lifetime = vars->range;
        lifetime /= speed;
        vars->timer = FloatToInt(lifetime);
        vars->timer_step = 1.0f / IntToFloat(vars->timer);
        object->scale = object->pclass->scale * 6.0f;
        object->state = 0;
        vars->target = target;
        if (target) {
            data = moby_get_target_info(target);
            if (data) data->unk_1E |= 0x80;
        }
        vars->unk_40 = 1.0f;
        vars->roll_speed = math_random_float_range(0.0f, 0.06981318f);
        vars->pitch_speed = math_random_float_range(0.0f, 0.13962635f);
        vars->yaw_speed = math_random_float_range(0.0f, 0.2792527f);
        object->rot[0] = math_random_angle();
        object->rot[1] = math_random_angle();
        object->rot[2] = math_random_angle();
        vars->spin_x = math_random_angle();
        vars->spin_y = math_random_angle();
        vars->spin_z = math_random_angle();
        vars->slot_index = ((LancerVars *)parent->pvars)->owner_index;
        vars->slot_class = parent->oclass;
        valid = save_is_record_value(vars->slot_class, vars->slot_index);
        if (!valid) {
            DeleteMoby(object);
            return 0;
        }
        count = g_moving_effect_next_slot;
        vars->trail_length = 0;
        g_glowing_trail_scroll = 0.0f;
        if ((unsigned int)count >= 16) g_moving_effect_next_slot = 0;
        vars->ribbon = g_moving_effect_next_slot;
        if (++g_moving_effect_next_slot >= 16) g_moving_effect_next_slot = 0;
        vars->effect_slot = part_alloc_effect_slot(object, 1.0f, 1.0f, 1.0f, 0);
        gfx_register_overlay_draw_callback(glowing_trail_update, object);
        refresh_moby_spatial_bounds(object);
    }
    return object;
}
