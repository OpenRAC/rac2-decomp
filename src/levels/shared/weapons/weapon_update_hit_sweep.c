#include "common.h"
#include "units.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"


extern char g_area_hit_targets[];
extern int coll_process_hit(void *, float, int, void *, int);


/* Each frame, tests a growing area in front of the weapon for a hit and applies damage, then removes the object after 15 frames. */
void weapon_update_hit_sweep(Moby *object)
{
    VecQuad local;
    unsigned char *globals=g_item_slot_to_record;
    unsigned char *table=(unsigned char *)&g_weapon_l00_table[0].is_weapon;
    float limit, amount;
    int effect;
    object->flags|=MOBY_HIDDEN | MOBY_NO_ANIM;
    limit=(IntToFloat(table[globals[12]*0xE0+4]!=0)+1.0f)*3.0f-0.5f;
    amount=IntToFloat(object->command);
    amount=math_lerp_float(0.5f,limit,amount*PER_SEC(4));
    effect=coll_process_hit(object->position, amount, 0x10, object, 0);
    local=*(VecQuad *)object->position;
    moby_queue_knockback_for_nodes(object,&local,g_area_hit_targets,effect,0,0x830000,2,1,*(float *)(table+globals[12]*0xE0+0x70),1.0f,1.0f);
    object->command++;
    if(object->command>15) DeleteMoby(object);
}
