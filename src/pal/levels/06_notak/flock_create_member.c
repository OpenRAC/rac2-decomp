#include "common.h"
#include "units.h"
#include "vector_math.h"
#include "game/moby.h"

#include "moby_classes.h"
#include "pvars/flock_member.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* Creates one flying child for a spawner, with a random spin, its launch motion and the spawner as owner (PAL: 50 Hz timings). */
char *flock_create_member_pal(char *owner, VecQuad *position, VecQuad *motion, int field1a, int field1c)
{
    FlockMemberVars *vars;
    Moby *member;
    float angle;
    u8 byte1c = (u8)field1c;
    u8 byte1a = (u8)field1a;

    member = (char *)CreateMoby(MOBY_CLASS_FLOCK_MEMBER);
    if (member != 0) {
        vars = member->pvars;
        vars->owner = owner;
        qcopy(member->position, position);
        qcopy(vars, motion);
        {
            angle = math_random_float_range(-PI, PI);
            member->rot[0] = angle;
            angle = math_random_float_range(-PI, PI);
            member->rot[1] = angle;
        }
        vars->timeout = 0x1A1;
        vars->successor = 0;
        member->update_dist = 0xFF;
        member->draw_dist = 0x40;
        member->in_view = 1;
        member->state = 0;
        angle = member->pclass->scale * 0.3f;
        member->scale = angle;
        vars->slot_byte = byte1c;
        vars->kind_byte = byte1a;
        vars->cooldown = 0;
        refresh_moby_spatial_bounds(member);
    }
    return member;
}
