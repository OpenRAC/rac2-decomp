#include "common.h"
#include "structs/vector.h"
#include "game/animation.h"
#include "game/ui.h"
#include "vector_math.h"
#include "game/moby.h"
#include "structs/moby.h"

typedef struct {
    char pad[0x48];
    unsigned char *anims[1];
} Model;

/* anim_start_blended_pal, the PAL copy of anim_start_blended: the same C, with one added test that
   clears +0x44 when +0x42 equals +0x43 and bit 1 of +0x60 is set. */

extern void func_PAL_002A2E30(void *, int);
extern VecQuad g_blend_matrices[];

/* Starts a blended animation on a moby: picks a free blend slot, saves the current pose into it and fades to the new animation over the given number of frames (PAL). */
void anim_start_blended_pal(Moby *object, int animation, int frame, int rate)
{
    int count;
    int slot;
    float reciprocal;

    count = (((Model *)object->pclass))->anims[animation][0x10];
    if (frame >= count)
        frame = count - 1;

    if (rate <= 0) {
        anim_start_immediate(object, animation, frame);
        return;
    }

    if (object->seq == object->next_seq && (object->anim_flags & 2))
        *(unsigned int *)&object->anim_time = 0;

    if (0.025f < object->anim_time ||
        (unsigned int)object->anim_slots != 0 ||
        object->manips != 0) {
        slot = moby_alloc_object_slot(object);
        if (slot >= 0) {
            func_PAL_002A2E30(object, slot | 0x300);
            qcopy(&g_blend_matrices[slot], object->unk_80);
            if (object->seq != 0xFF)
                object->blend_from_seq = object->seq;
            object->seq = 0xFF;
            object->frame = slot;
        }
    }

    object->next_frame = frame;
    object->next_seq = animation;
    update_moby_animation_state(object);
    object->anim_speed = 1.0f;
    reciprocal = 1.0f / IntToFloat(rate);
    object->anim_time = 0.0f;
    object->anim_flags &= ~MOBY_ANIM_ENDED;
    object->blend_rate = reciprocal;
    object->loop_sound = (((Model *)object->pclass))->anims[animation][0x11];
}
