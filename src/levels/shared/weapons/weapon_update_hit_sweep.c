#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"


extern u8 g_item_slot_to_record[];
extern WeaponRow g_weapon_l00_table[];
extern char g_area_hit_targets[];
extern float IntToFloat(int);
extern float math_lerp_float(float,float,float);
extern int coll_process_hit(float, void *, int, void *, int);
extern void moby_queue_knockback_for_nodes(void *,void *,void *,int,int,int,int,int,float,float,float);
extern void DeleteMoby(void *);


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
    amount=math_lerp_float(0.5f,limit,amount*0.06666667014360428f);
    effect=coll_process_hit(amount, object->position, 0x10, object, 0);
    local=*(VecQuad *)object->position;
    moby_queue_knockback_for_nodes(object,&local,g_area_hit_targets,effect,0,0x830000,2,1,*(float *)(table+globals[12]*0xE0+0x70),1.0f,1.0f);
    object->command++;
    if(object->command>15) DeleteMoby(object);
}
