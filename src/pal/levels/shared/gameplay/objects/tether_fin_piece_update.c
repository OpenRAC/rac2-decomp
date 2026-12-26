#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TetherFinPieceUpdateVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ f32 unk_0C;
} TetherFinPieceUpdateVars;

extern void DeleteMoby(char *object);
extern void offset_moby_class_point_pairs(char *object, int mode, int delta);
extern float math_random_float_range(float low, float high);
extern float math_wrap_angle_to_pi(float angle);
extern float FastAddRotations(float value, float amount);
extern void func_002A10E8(char *object);

/* Fin piece update: follows its owner, steps its spin along the point pairs and adds a random scale flicker. (PAL: 0x15 fin limit) */
void tether_fin_piece_update_pal(Moby *object)
{
    TetherFinPieceUpdateVars *state = object->pvars;
    Moby *other = state->unk_08;
    unsigned char tag = other->state;

    if (tag == 0 || (tag & 0xF0) == 0xF0) {
        DeleteMoby(object);
        return;
    }
    if (other != 0) {
        if ((object->flags & MOBY_HIDDEN) != (other->flags & MOBY_HIDDEN)) {
            unsigned short bits = object->flags & ~MOBY_HIDDEN;

            object->flags = bits;
            bits |= *(unsigned short *)(((char *)state->unk_08) + 0x34) & 1;
            object->flags = bits;
        }
    }
    if (g_hero.items[0].ready_frames < 0x15)
        object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
    {
        int current = state->unk_04;
        int next = current - 0xC0;
        int delta = -0xC0;

        state->unk_04 = next;
        if (next >= 0x1001) {
            delta = -0x10C0;
            state->unk_04 = current - 0x10C0;
        } else if (next < 0) {
            delta = 0xF40;
            state->unk_04 = current + 0xF40;
        }
        offset_moby_class_point_pairs(object->pclass, 0, delta);
    }
    object->scale = object->pclass->scale
                                * state->unk_0C * math_random_float_range(0.5f, 1.0f);
    object->rot[1] = FastAddRotations(object->rot[1],
                                             math_wrap_angle_to_pi(state->unk_0C));
    func_002A10E8(object);
}


