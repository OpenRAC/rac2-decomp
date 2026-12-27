#include "common.h"
#include "units.h"
#include "pvars/lancer.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/save.h"
#include "game/render.h"
typedef struct E2CounterState {
    int slot;
    char pad_04[0x0c];
    int field_10;
} E2CounterState;
extern struct E2Player { char p[0x760]; float v[4]; char p2[0x1500-0x770]; int flag; char p3[0x24ec-0x1504]; short mode; } g_moving_effect_hero_state NOT_SDA;
extern unsigned char g_moving_effect_weapon_id NOT_SDA;
extern struct E2Weapon { char p[0x50]; float speed; char p2[224-0x54]; } g_moving_effect_weapon_table[] NOT_SDA;
extern void moby_update_pulsating_scale(char *);
extern int g_moving_effect_next_slot SDATA(ref_L00_003E2180_17);
extern float g_glowing_trail_scroll SDATA(D_L00_001B05B4);
extern int part_alloc_effect_slot(char *, float, float, float, int);
extern void glowing_trail_update(void);

/* Creates a moving effect aimed at a target or along the player direction. */
char *CreateTargetedMovingEffect(char *pos, Moby *parent, Moby *target, float scale)
{
    float point[4], offset[4];
    Moby *object = CreateMoby(0xbfe /* moby class 3070 */);
    E2CounterState *state;
    char *data;
    float speed, lifetime;
    int valid, count;
    if (object) {
        state = object->pvars;
        object->update_dist = 255;
        object->flags = MOBY_OWN_MATRIX;
        object->draw_dist = 255;
        object->in_view = 1;
        object->parent = parent;
        object->state = 0;
        *(float *)((u8 *)state + 0x30) = scale;
        speed = ((struct E2Weapon *)((char *)g_moving_effect_weapon_table + g_moving_effect_weapon_id * 224))->speed * (1.0f / 60.0f);
        if (g_moving_effect_hero_state.mode == 1) {
            vec_scale_to_length((u8 *)state + 0x20, parent->rot_rows[1], -speed);
        } else if (target) {
            qcopy(point, target->position);
            data = moby_get_target_info(target);
            if (data) {
                gravity_get_up_direction(target->position, offset, 1);
                FastVecScale(offset, offset, *(float *)(data + 0x10));
                FastVecAdd(point, point, offset);
            }
            FastVecSub((u8 *)state + 0x20, point, pos);
            vec_scale_to_length((u8 *)state + 0x20, (u8 *)state + 0x20, speed);
        } else if (g_moving_effect_hero_state.flag) {
            math_compute_aim_direction((u8 *)state + 0x20, pos, speed, 30.0f, DEG(20));
        } else {
            vec_scale_to_length((u8 *)state + 0x20, g_moving_effect_hero_state.v, speed);
        }
        qcopy(object->position, pos);
        *(float *)((u8 *)state + 0x2c) = speed;
        moby_update_pulsating_scale(object);
        lifetime = *(float *)((u8 *)state + 0x30);
        lifetime /= speed;
        *(int *)((u8 *)state + 0x38) = FloatToInt(lifetime);
        *(float *)((u8 *)state + 0x3c) = 1.0f / IntToFloat(*(int *)((u8 *)state + 0x38));
        object->scale = object->pclass->scale * 6.0f;
        object->state = 0;
        *(char **)((u8 *)state + 0x1c) = target;
        if (target) {
            data = moby_get_target_info(target);
            if (data) *(unsigned short *)(data + 0x1e) |= 0x80;
        }
        *(float *)((u8 *)state + 0x40) = 1.0f;
        *(float *)((u8 *)state + 0x44) = math_random_float_range(0.0f, 0.06981318f);
        *(float *)((u8 *)state + 0x48) = math_random_float_range(0.0f, 0.13962635f);
        *(float *)((u8 *)state + 0x4c) = math_random_float_range(0.0f, 0.2792527f);
        object->rot[0] = math_random_angle();
        object->rot[1] = math_random_angle();
        object->rot[2] = math_random_angle();
        *(float *)((u8 *)state + 4) = math_random_angle();
        *(float *)((u8 *)state + 8) = math_random_angle();
        *(float *)((u8 *)state + 0xC) = math_random_angle();
        *(int *)((u8 *)state + 0x14) = ((LancerVars *)parent->pvars)->owner_index;
        *(int *)((u8 *)state + 0x18) = parent->oclass;
        valid = save_is_record_value(*(int *)((u8 *)state + 0x18), *(int *)((u8 *)state + 0x14));
        if (!valid) {
            DeleteMoby(object);
            return 0;
        }
        count = g_moving_effect_next_slot;
        state->field_10 = 0;
        g_glowing_trail_scroll = 0.0f;
        if ((unsigned int)count >= 16) g_moving_effect_next_slot = 0;
        state->slot = g_moving_effect_next_slot;
        if (++g_moving_effect_next_slot >= 16) g_moving_effect_next_slot = 0;
        *(int *)((u8 *)state + 0x34) = part_alloc_effect_slot(object, 1.0f, 1.0f, 1.0f, 0);
        gfx_register_overlay_draw_callback(glowing_trail_update, object);
        refresh_moby_spatial_bounds(object);
    }
    return object;
}
