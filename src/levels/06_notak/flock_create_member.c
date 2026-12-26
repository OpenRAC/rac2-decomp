#include "names.h"
/* Allocate a flock member and initialize its complete vectors and orientation. */
#include "common.h"
#include "structs/moby.h"

extern float math_random_float_range(float, float);
extern void func_002A0F48(char *);

typedef int TI128 __attribute__((mode(TI)));

/* Creates a flock member (moby class 1886) at the given position with the given starting motion
   vector, a random orientation and 30% of its class scale. field1a and field1c are stored as
   bytes at +0x1A and +0x1C of its pvars. Returns the new moby, or 0 if none could be created. */
char *flock_create_member(char *owner, TI128 *position, TI128 *motion, int field1a, int field1c)
{
    char *vars;
    Moby *member;
    float angle;
    u8 byte1c = (u8)field1c;
    u8 byte1a = (u8)field1a;

    member = (char *)CreateMoby(0x75E /* moby class 1886 */);
    if (member != 0) {
        vars = member->pvars;
        *(char **)(vars + 0x10) = owner;
        qcopy(member->position, position);
        qcopy(vars, motion);
        {
            angle = math_random_float_range(-3.1415927f, 3.1415927f);
            member->rot[0] = angle;
            angle = math_random_float_range(-3.1415927f, 3.1415927f);
            member->rot[1] = angle;
        }
        *(unsigned short *)(vars + 0x18) = 0x1F4;
        *(int *)(vars + 0x14) = 0;
        member->update_dist = 0xFF;
        member->draw_dist = 0x40;
        member->in_view = 1;
        member->state = 0;
        angle = *(float *)((int)((u8 *)member->pclass) + 0x24) * 0.3f;
        member->scale = angle;
        *(unsigned char *)(vars + 0x1C) = byte1c;
        *(unsigned char *)(vars + 0x1A) = byte1a;
        *(unsigned char *)(vars + 0x1B) = 0;
        func_002A0F48(member);
    }
    return member;
}
