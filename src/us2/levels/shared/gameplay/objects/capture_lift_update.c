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
extern CheckpointState g_level_l02_state, g_level_l02_checkpoint;
extern u8 g_moby_nibble_table[];
extern int g_current_map_index MACRO_ADDR;

/* Advance the captured child's rising and settling states. */
void capture_lift_update_us2(Moby *moby)
{
    CaptureState *capture=moby->pvars;
    if (capture->child && moby_is_state_six(capture->child)) {
        int map_offset=g_current_map_index<<10;
        unsigned short save_index;
        g_level_l02_state.mobys.gone[*(short *)(capture->child+0xB2)]=0;
        g_level_l02_checkpoint.mobys.gone[*(short *)(capture->child+0xB2)]=0;
        save_index=*(unsigned short *)(capture->child+0xB2);
        {
            u8 *entry=&g_moby_nibble_table[((short)save_index>>1)+map_offset];
            unsigned flags=*entry;
            unsigned value=flags&0xF8;
            if (save_index&1) value=flags&0x8F;
            *entry=value;
        }
        capture->child=0;
        capture->speed=0;
    }
    switch (moby->state) {
    case 0:
        capture->child=0;
        capture->speed=0;
        moby_set_state(moby,1,-1);
        if(moby->next_seq) anim_start_blended(moby,0,0,7);
        return;
    case 2:
        if (flag_set_first_pending(moby)) {
            if(moby->next_seq!=1) anim_start_blended(moby,1,0,7);
            moby->anim_speed=1;
        }
        if (!capture->child) {
            moby_set_state(moby,4,-1);
            return;
        }
        *(float *)(capture->child+0x18)+=capture->speed;
        *(float *)(capture->child+0xF8)=FastAddRotations(*(float *)(capture->child+0xF8),capture->turn);
        if (!(moby->anim_flags&MOBY_ANIM_ENDED)) return;
        moby_set_state(moby,3,-1);
        return;
    case 3:
        if (flag_set_first_pending(moby)) moby->anim_speed=0;
        if (!capture->child) {
            moby_set_state(moby,4,-1);
            return;
        }
        {
            u8 *child_vars=*(u8 **)(capture->child+0x68);
            *(float *)(capture->child+0x18)+=capture->speed;
            *(float *)(capture->child+0xF8)=FastAddRotations(*(float *)(capture->child+0xF8),capture->turn);
            *(int *)(child_vars+0xAC)=2;
            if (!(*(float *)(capture->child+0x18)>moby->position[2]+0.2f)) return;
            *(int *)(child_vars+0xAC)=8;
        }
        moby_set_state(moby,4,-1);
        return;
    case 4:
        if (flag_set_first_pending(moby)) {
            if(moby->next_seq!=2) anim_start_blended(moby,2,0,7);
            moby->anim_speed=1;
        }
        if (!(moby->anim_flags&MOBY_ANIM_ENDED)) return;
        if (capture->child) capture->height=*(float *)(capture->child+0x18);
        moby_set_state(moby,1,-1);
        if(moby->next_seq) anim_start_blended(moby,0,0,7);
        return;
    case 1:
        if (!capture->child) return;
        if (*(float *)(capture->child+0x18)==capture->height)
            *(int *)(*(u8 **)(capture->child+0x68)+0xAC)=2;
        else
            capture->height=*(float *)(capture->child+0x18);
        return;
    }
}
