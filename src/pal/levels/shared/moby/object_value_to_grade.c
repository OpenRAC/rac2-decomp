#include "common.h"

#include "pvars/megarocket_cannon.h"
#include "structs/moby.h"


/* Reads the halfword at +0x1A of the object's node and grades it: 4 at or above 90, 3 above 60,
   2 above 30, else 1. The two lower bounds stay in variables, which is what keeps them in
   registers instead of an immediate compare. */
int object_value_to_grade_pal(Moby *object)
{
    int value = ((MegarocketCannonVars *)object->pvars)->charge;
    int upper = 0x32;
    int lower = 0x19;
    int result = 1;

    if (value >= 0x4B)
        result = 4;
    else if (upper < value)
        result = 3;
    else if (lower < value)
        result = 2;
    return result;
}
