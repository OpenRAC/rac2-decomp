#include "common.h"
#include "units.h"
#include "pvars/teleporter.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"

/* Create the three orbiting children with evenly spaced headings. */
void SpawnOrbitingChildren(Moby *object)
{
    u8 **slot=(u8 **)&((TeleporterVars *)object->pvars)->door_moby;
    int i=0;
    do {
        *slot=CreateMoby(0xC61 /* moby class 3169 */);
        ((Moby *)(*slot))->draw_dist=0x40;
        (*slot)[0x31]=1;
        ((Moby *)(*slot))->light=g_hero.moby->light;
        ((Moby *)(*slot))->flags=object->flags;
        {
            Moby *child=*slot;
            float heading;
            qcopy(child->position,object->position);
            qcopy(child->rot,object->rot);
            heading=FastAddRotations(child->rot[2],(float)i*DEG(120));
            ((Moby *)(*slot))->rot[2]=heading;
        }
        slot++;
        i++;
    } while (i<3);
}
