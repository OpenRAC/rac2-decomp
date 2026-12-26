#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct FallingObjectVars {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ u8 pad_94[0x4];
    /* 0x98 */ f32 unk_98;
    /* 0x9C */ s32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x4];
    /* 0xA4 */ s32 unk_A4;
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ s32 unk_AC;
} FallingObjectVars;

typedef unsigned int UpdateQuad __attribute__((mode(TI)));
typedef union { UpdateQuad q; float f[4]; } UpdateVec;
extern int g_flash_frame_counter MACRO_ADDR;
extern int g_aim_hit_result NOT_SDA;
extern float g_falling_object_rate __attribute__((sda));
extern UpdateVec g_falling_object_vec __attribute__((sda));
extern char g_effect_color_params[] __attribute__((sda));
extern float func_0031CD58(void *, int, float);
extern int platform_is_player_inside_footprint(void *);
extern void func_002EF398(void *, void *, void *);
extern void func_0031D090(void *, void *, int, void *, float);
extern void func_0031D2B0(void *, void *);
extern float func_002EF078(void *, void *);
extern void func_00327FF8(void *, int, int, int, int, int, int, void *);
extern void func_003629B8(int, int, void *);
extern void func_002EEEE8(void *, void *, void *);
extern void func_00323370(void *, void *, void *, void *);
/* Updates the falling object: it drops to the ground, hurts the player if it lands on
   them, and wakes up when the player stays close for a while. */
void falling_l17_object_update(Moby *self) {
    UpdateVec oldpos, delta;
    char collision[0x30];
    char *position;
    FallingObjectVars *data = self->pvars;
    float ground;
    if (data->unk_AC == 1) return;
    position = self->position;
    oldpos.q = *(UpdateQuad *)self->position;
    if (self->state == 0) {
        if (data->unk_90 != -1) {
            ground = func_0031CD58(position, 0, 0.5f);
            data->unk_9C = g_aim_hit_result;
            if (ground < self->position[2]) {
                data->unk_98 += g_falling_object_rate * 0.00027777778f;
                self->position[2] -= data->unk_98;
            } else {
                data->unk_98 = 0;
                self->position[2] = ground;
            }
            if (platform_is_player_inside_footprint(self)) {
                func_002EF398(&delta, &g_falling_object_vec, self->rot_rows);
                func_0031D090(collision, self, 0x10001, &delta, 2.0f);
                func_0031D2B0(g_hero.moby, collision);
            }
        }
    }
    if (g_flash_frame_counter >= 31) {
        if (data->unk_A4 == 0 && data->unk_A8 >= 51 &&
            func_002EF078(position, &g_hero.motion) < 15.0f && self->state == 0) {
            func_00327FF8(self, 0x931, 0, 0x931, 4, 6, 0, g_effect_color_params);
            func_003629B8(0, 0, self);
            self->state = 1;
            self->collision = 0;
            self->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            return;
        } else if (data->unk_A4) {
            data->unk_A4 = 0;
            data->unk_A8 = 0;
        } else {
            data->unk_A8 += 1;
        }
    }
    func_002EEEE8(&delta, position, &oldpos);
    func_00323370((char *)data + 0x50, &delta, self->rot, self->rot);
}
