#include "common.h"
#include "pvars/lancer.h"
#include "structs/moby.h"
typedef struct E2CounterState {
    int slot;
    char pad_04[0x0c];
    int field_10;
} E2CounterState;
extern char *ref_L00_003E2180_00(int);
extern struct E2Player { char p[0x760]; float v[4]; char p2[0x1500-0x770]; int flag; char p3[0x24ec-0x1504]; short mode; } g_moving_effect_hero_state NOT_SDA;
extern unsigned char g_moving_effect_weapon_id NOT_SDA;
extern struct E2Weapon { char p[0x50]; float speed; char p2[224-0x54]; } g_moving_effect_weapon_table[] NOT_SDA;
extern void ref_L00_003E2180_04(void *, void *, float);
extern char *ref_L00_003E2180_05(char *);
extern void ref_L00_003E2180_06(void *, void *, int);
extern void ref_L00_003E2180_07(void *, void *, float);
extern void ref_L00_003E2180_08(void *, void *, void *);
extern void ref_L00_003E2180_09(void *, void *, void *);
extern void ref_L00_003E2180_10(void *, void *, float, float, float);
extern void ref_L00_003E2180_11(char *);
extern int ref_L00_003E2180_12(float);
extern float ref_L00_003E2180_13(int);
extern float ref_L00_003E2180_14(float, float);
extern float ref_L00_003E2180_15(void);
extern int ref_L00_003E2180_16(int, int);
extern int g_moving_effect_next_slot SDATA(ref_L00_003E2180_17);
extern float ref_L00_003E2180_18 SDATA(ref_L00_003E2180_18);
extern void ref_L00_003E2180_19(char *);
extern int ref_L00_003E2180_20(char *, float, float, float, int);
extern void ref_L00_003E2180_21(void *, char *);
extern void ref_L00_003E2180_22(void);
extern void ref_L00_003E2180_23(char *);

/* Creates a moving effect aimed at a target or along the player direction. */
char *CreateTargetedMovingEffect(char *pos, Moby *parent, Moby *target, float scale)
{
    float point[4], offset[4];
    Moby *object = ref_L00_003E2180_00(0xbfe /* moby class 3070 */);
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
            ref_L00_003E2180_04((u8 *)state + 0x20, parent->rot_rows[1], -speed);
        } else if (target) {
            qcopy(point, target->position);
            data = ref_L00_003E2180_05(target);
            if (data) {
                ref_L00_003E2180_06(target->position, offset, 1);
                ref_L00_003E2180_07(offset, offset, *(float *)(data + 0x10));
                ref_L00_003E2180_08(point, point, offset);
            }
            ref_L00_003E2180_09((u8 *)state + 0x20, point, pos);
            ref_L00_003E2180_04((u8 *)state + 0x20, (u8 *)state + 0x20, speed);
        } else if (g_moving_effect_hero_state.flag) {
            ref_L00_003E2180_10((u8 *)state + 0x20, pos, speed, 30.0f, 0.349065899848938f);
        } else {
            ref_L00_003E2180_04((u8 *)state + 0x20, g_moving_effect_hero_state.v, speed);
        }
        qcopy(object->position, pos);
        *(float *)((u8 *)state + 0x2c) = speed;
        ref_L00_003E2180_11(object);
        lifetime = *(float *)((u8 *)state + 0x30);
        lifetime /= speed;
        *(int *)((u8 *)state + 0x38) = ref_L00_003E2180_12(lifetime);
        *(float *)((u8 *)state + 0x3c) = 1.0f / ref_L00_003E2180_13(*(int *)((u8 *)state + 0x38));
        object->scale = object->pclass->scale * 6.0f;
        object->state = 0;
        *(char **)((u8 *)state + 0x1c) = target;
        if (target) {
            data = ref_L00_003E2180_05(target);
            if (data) *(unsigned short *)(data + 0x1e) |= 0x80;
        }
        *(float *)((u8 *)state + 0x40) = 1.0f;
        *(float *)((u8 *)state + 0x44) = ref_L00_003E2180_14(0.0f, 0.06981317698955536f);
        *(float *)((u8 *)state + 0x48) = ref_L00_003E2180_14(0.0f, 0.13962635397911072f);
        *(float *)((u8 *)state + 0x4c) = ref_L00_003E2180_14(0.0f, 0.27925270795822144f);
        object->rot[0] = ref_L00_003E2180_15();
        object->rot[1] = ref_L00_003E2180_15();
        object->rot[2] = ref_L00_003E2180_15();
        *(float *)((u8 *)state + 4) = ref_L00_003E2180_15();
        *(float *)((u8 *)state + 8) = ref_L00_003E2180_15();
        *(float *)((u8 *)state + 0xC) = ref_L00_003E2180_15();
        *(int *)((u8 *)state + 0x14) = ((LancerVars *)parent->pvars)->owner_index;
        *(int *)((u8 *)state + 0x18) = parent->oclass;
        valid = ref_L00_003E2180_16(*(int *)((u8 *)state + 0x18), *(int *)((u8 *)state + 0x14));
        if (!valid) {
            ref_L00_003E2180_19(object);
            return 0;
        }
        count = g_moving_effect_next_slot;
        state->field_10 = 0;
        ref_L00_003E2180_18 = 0.0f;
        if ((unsigned int)count >= 16) g_moving_effect_next_slot = 0;
        state->slot = g_moving_effect_next_slot;
        if (++g_moving_effect_next_slot >= 16) g_moving_effect_next_slot = 0;
        *(int *)((u8 *)state + 0x34) = ref_L00_003E2180_20(object, 1.0f, 1.0f, 1.0f, 0);
        ref_L00_003E2180_21(ref_L00_003E2180_22, object);
        ref_L00_003E2180_23(object);
    }
    return object;
}
