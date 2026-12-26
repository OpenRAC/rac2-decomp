#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct RotatingPieceVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u8 pad_0C[0x4];
    /* 0x10 */ f32 heading;
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ void *child;
} RotatingPieceVars;

typedef int TI128 __attribute__((mode(TI)));
extern void STUB_printf(const char *, ...);
extern char g_str_rotating_piece_spawn_failed[];

/* Known actor prefix; later fields and complete extent remain unspecified. */
typedef struct ActorPrefix {
    TI128 first, position;
    u8 reserved20[0x10];
    u8 mode, active;
    u16 kind, flags;
} ActorPrefix;

/* Update for the moby class 2163 rotating piece. On the first frame it remembers its start angle and spawns a linked helper object that copies its flags and position. */
void rotating_piece_update(Moby *object) {
    RotatingPieceVars *data = object->pvars;
    u8 *child;
    if (object->state == 0) {
        data->unk_04 = 0;
        object->state = 1;
        object->update_dist = 0x80;
        {
            f32 heading = object->rot[2];
            int value = data->unk_14;
            data->unk_08 = 0;
            data->heading = heading;
            data->unk_18 = value;
        }
        child = CreateMoby(0xAFC /* moby class 2812 */);
        data->child = child;
        if (child) {
            child[0x30] = object->update_dist;
            {
                ActorPrefix *metadata = data->child;
                metadata->kind = ((ActorPrefix *)object)->kind;
            }
            {
                ActorPrefix *snapshot = data->child;
                snapshot->position = ((ActorPrefix *)object)->position;
            }
            {
                ActorPrefix *flags = data->child;
                flags->flags |= 0x41;
            }
        } else {
            STUB_printf(g_str_rotating_piece_spawn_failed, object->uid);
        }
    }
}
