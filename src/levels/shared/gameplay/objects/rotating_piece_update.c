#include "common.h"
#include "pvars/rotating_piece.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern void STUB_printf(const char *, ...);
extern char g_str_rotating_piece_spawn_failed[];

/* Known actor prefix; later fields and complete extent remain unspecified. */
typedef struct ActorPrefix {
    VecQuad first, position;
    u8 reserved20[0x10];
    u8 mode, active;
    u16 kind, flags;
} ActorPrefix;

/* Update for the moby class 2163 rotating piece. On the first frame it remembers its start angle and spawns a linked helper object that copies its flags and position. */
void rotating_piece_update(Moby *object) {
    RotatingPieceVars *data = object->pvars;
    Moby *child;
    if (object->state == 0) {
        data->unk_04 = 0;
        object->state = 1;
        object->update_dist = 0x80;
        {
            f32 heading = object->rot[2];
            int value = data->step;
            data->unk_08 = 0;
            data->heading = heading;
            data->unk_18 = value;
        }
        child = CreateMoby(0xAFC /* moby class 2812 */);
        data->child = child;
        if (child) {
            (child->update_dist) = object->update_dist;
            {
                ActorPrefix *metadata = (void *)data->child;
                metadata->kind = ((ActorPrefix *)object)->kind;
            }
            {
                ActorPrefix *snapshot = (void *)data->child;
                snapshot->position = ((ActorPrefix *)object)->position;
            }
            {
                ActorPrefix *flags = (void *)data->child;
                flags->flags |= 0x41;
            }
        } else {
            STUB_printf(g_str_rotating_piece_spawn_failed, object->uid);
        }
    }
}
