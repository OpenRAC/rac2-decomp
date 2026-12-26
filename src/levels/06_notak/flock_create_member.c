#include "names.h"
/* Allocate a flock member and initialize its complete vectors and orientation. */
#include "common.h"
#include "pvars/flock_member.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float math_random_float_range(float, float);
extern void func_002A0F48(char *);


/* Creates a flock member (moby class 1886) at the given position with the given starting motion
   vector, a random orientation and 30% of its class scale. field1a and field1c are stored as
   bytes at +0x1A and +0x1C of its pvars. Returns the new moby, or 0 if none could be created. */
char *flock_create_member(char *owner, VecQuad *position, VecQuad *motion, int field1a, int field1c)
{
    FlockMemberVars *vars;
    Moby *member;
    float angle;
    u8 byte1c = (u8)field1c;
    u8 byte1a = (u8)field1a;

    member = (char *)CreateMoby(0x75E /* moby class 1886 */);
    if (member != 0) {
        vars = member->pvars;
        vars->owner = owner;
        qcopy(member->position, position);
        qcopy(vars, motion);
        {
            angle = math_random_float_range(-3.1415927f, 3.1415927f);
            member->rot[0] = angle;
            angle = math_random_float_range(-3.1415927f, 3.1415927f);
            member->rot[1] = angle;
        }
        vars->unk_18 = 0x1F4;
        vars->unk_14 = 0;
        member->update_dist = 0xFF;
        member->draw_dist = 0x40;
        member->in_view = 1;
        member->state = 0;
        angle = *(float *)((int)((u8 *)member->pclass) + 0x24) * 0.3f;
        member->scale = angle;
        vars->slot_byte = byte1c;
        vars->kind_byte = byte1a;
        vars->unk_1B = 0;
        func_002A0F48(member);
    }
    return member;
}
