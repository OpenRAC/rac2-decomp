#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "vector_math.h"
#include "structs/checkpoint.h"

/* capture_lift_update_us2, the USA v2.00 copy of capture_lift_update: the same C, with the released child's
   save records cleared. */

typedef struct { u8 *child; float speed,turn,height; } CaptureState;
extern CheckpointState g_level_state_l02, g_level_checkpoint_l02;
extern u8 g_moby_kill_counts[];
extern int g_current_map_index MACRO_ADDR;

/* Advance the captured child's rising and settling states. */
void capture_lift_update_us2(Moby *object)
{
    CaptureState *capture=object->pvars;
    if (capture->child && moby_is_state_six(capture->child)) {
        int map_offset=g_current_map_index<<10;
        unsigned short save_index;
        g_level_state_l02.mobys.gone[((Moby *)capture->child)->uid]=0;
        g_level_checkpoint_l02.mobys.gone[((Moby *)capture->child)->uid]=0;
        save_index=((Moby *)capture->child)->uid;
        {
            u8 *entry=&g_moby_kill_counts[((short)save_index>>1)+map_offset];
            unsigned flags=*entry;
            unsigned value=flags&0xF8;
            if (save_index&1) value=flags&0x8F;
            *entry=value;
        }
        capture->child=0;
        capture->speed=0;
    }
    switch (object->state) {
    case 0:
        capture->child=0;
        capture->speed=0;
        moby_set_state(object,1,-1);
        if(object->next_seq) anim_start_blended(object,0,0,7);
        return;
    case 2:
        if (moby_enters_state(object)) {
            if(object->next_seq!=1) anim_start_blended(object,1,0,7);
            object->anim_speed=1;
        }
        if (!capture->child) {
            moby_set_state(object,4,-1);
            return;
        }
        ((Moby *)capture->child)->position[2]+=capture->speed;
        ((Moby *)capture->child)->rot[2]=FastAddRotations(((Moby *)capture->child)->rot[2],capture->turn);
        if (!(object->anim_flags&MOBY_ANIM_ENDED)) return;
        moby_set_state(object,3,-1);
        return;
    case 3:
        if (moby_enters_state(object)) object->anim_speed=0;
        if (!capture->child) {
            moby_set_state(object,4,-1);
            return;
        }
        {
            u8 *data=((u8 *)((Moby *)capture->child)->pvars);
            ((Moby *)capture->child)->position[2]+=capture->speed;
            ((Moby *)capture->child)->rot[2]=FastAddRotations(((Moby *)capture->child)->rot[2],capture->turn);
            *(int *)(data+0xAC)=2;
            if (!(((Moby *)capture->child)->position[2]>object->position[2]+0.2f)) return;
            *(int *)(data+0xAC)=8;
        }
        moby_set_state(object,4,-1);
        return;
    case 4:
        if (moby_enters_state(object)) {
            if(object->next_seq!=2) anim_start_blended(object,2,0,7);
            object->anim_speed=1;
        }
        if (!(object->anim_flags&MOBY_ANIM_ENDED)) return;
        if (capture->child) capture->height=((Moby *)capture->child)->position[2];
        moby_set_state(object,1,-1);
        if(object->next_seq) anim_start_blended(object,0,0,7);
        return;
    case 1:
        if (!capture->child) return;
        if (((Moby *)capture->child)->position[2]==capture->height)
            *(int *)(((u8 *)((Moby *)capture->child)->pvars)+0xAC)=2;
        else
            capture->height=((Moby *)capture->child)->position[2];
        return;
    }
}
