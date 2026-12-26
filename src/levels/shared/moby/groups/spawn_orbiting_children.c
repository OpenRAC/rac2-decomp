#include "common.h"
#include "pvars/teleporter.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern float FastAddRotations(float,float);

/* Create the three orbiting children with evenly spaced headings. */
void SpawnOrbitingChildren(Moby *object)
{
    u8 **slot=(u8 **)&((TeleporterVars *)object->pvars)->door_moby;
    int i=0;
    do {
        *slot=CreateMoby(0xC61 /* moby class 3169 */);
        *(u16 *)(*slot+0x32)=0x40;
        (*slot)[0x31]=1;
        *(u64 *)(*slot+0x38)=g_hero.moby->light;
        *(u16 *)(*slot+0x34)=object->flags;
        {
            Moby *child=*slot;
            float heading;
            qcopy(child->position,object->position);
            qcopy(child->rot,object->rot);
            heading=FastAddRotations(child->rot[2],(float)i*2.0943954f);
            *(float *)(*slot+0xF8)=heading;
        }
        slot++;
        i++;
    } while (i<3);
}
