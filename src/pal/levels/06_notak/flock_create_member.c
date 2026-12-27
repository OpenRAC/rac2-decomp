#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"

#include "moby_classes.h"
#include "pvars/flock_member.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Creates one flying child for a spawner, with a random spin, its launch motion and the spawner as owner (PAL: 50 Hz timings). */
char *flock_create_member_pal(char *owner, VecQuad *position, VecQuad *motion, int kind, int slot_index)
{
    FlockMemberVars *record;
    Moby *created;
    float angle;
    u8 slot_byte = (u8)slot_index;
    u8 kind_byte = (u8)kind;

    created = (char *)CreateMoby(MOBY_CLASS_FLOCK_MEMBER);
    if (created != 0) {
        record = created->pvars;
        record->owner = owner;
        qcopy(created->position, position);
        qcopy(record, motion);
        {
            angle = math_random_float_range(-PI, PI);
            created->rot[0] = angle;
            angle = math_random_float_range(-PI, PI);
            created->rot[1] = angle;
        }
        record->timeout = 0x1A1;
        record->successor = 0;
        created->update_dist = 0xFF;
        created->draw_dist = 0x40;
        created->in_view = 1;
        created->state = 0;
        angle = created->pclass->scale * 0.3f;
        created->scale = angle;
        record->slot_byte = slot_byte;
        record->kind_byte = kind_byte;
        record->cooldown = 0;
        refresh_moby_spatial_bounds(created);
    }
    return created;
}
