#include "common.h"
#include "structs/moby.h"
extern float FastAddRotations(float,float);
extern u8 g_hero_state[];
typedef struct { u8 pad[0x2290]; u8 *current; } ResidentView;

/* Create the three orbiting children with evenly spaced headings. */
void SpawnOrbitingChildren(Moby *object)
{
    u8 **slot=(u8 **)(object->pvars+0x14);
    int i=0;
    do {
        *slot=CreateMoby(0xC61 /* moby class 3169 */);
        *(u16 *)(*slot+0x32)=0x40;
        (*slot)[0x31]=1;
        *(u64 *)(*slot+0x38)=*(u64 *)(((ResidentView *)g_hero_state)->current+0x38);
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
