#include "common.h"
#include "structs/moby.h"

typedef int TI128 __attribute__((mode(TI)));
extern void STUB_printf(const char *, ...);
extern char g_str_rotating_piece_spawn_failed[];

/* Known actor prefix; later fields and complete extent remain unspecified. */
struct ActorPrefix {
    TI128 first, position;
    u8 reserved20[0x10];
    u8 mode, active;
    u16 kind, flags;
};

/* Update for the moby class 2163 rotating piece. On the first frame it remembers its start angle and spawns a linked helper object that copies its flags and position. */
void rotating_piece_update(Moby *object) {
    u8 *data = object->pvars;
    u8 *child;
    if (object->state == 0) {
        *(int *)(data + 4) = 0;
        object->state = 1;
        object->update_dist = 0x80;
        {
            f32 heading = object->rot[2];
            int value = *(int *)(data + 0x14);
            *(int *)(data + 8) = 0;
            *(f32 *)(data + 0x10) = heading;
            *(int *)(data + 0x18) = value;
        }
        child = CreateMoby(0xAFC /* moby class 2812 */);
        *(u8 **)(data + 0x1C) = child;
        if (child) {
            child[0x30] = object->update_dist;
            {
                struct ActorPrefix *metadata = *(struct ActorPrefix **)(data + 0x1C);
                metadata->kind = ((struct ActorPrefix *)object)->kind;
            }
            {
                struct ActorPrefix *snapshot = *(struct ActorPrefix **)(data + 0x1C);
                snapshot->position = ((struct ActorPrefix *)object)->position;
            }
            {
                struct ActorPrefix *flags = *(struct ActorPrefix **)(data + 0x1C);
                flags->flags |= 0x41;
            }
        } else {
            STUB_printf(g_str_rotating_piece_spawn_failed, object->uid);
        }
    }
}
