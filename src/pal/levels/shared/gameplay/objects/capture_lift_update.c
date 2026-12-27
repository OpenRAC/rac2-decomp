#include "common.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/animation.h"
#include "vector_math.h"
#include "structs/checkpoint.h"

typedef struct { u8 *child; float speed,turn,height; } CaptureState;

/* capture_lift_update_pal, the PAL copy of capture_lift_update: the same C, where the anim_start_blended
   argument 7 becomes 6 and a child taken by moby_is_state_six also has its flag bytes and its nibble
   in g_moby_nibble_table cleared. */

extern CheckpointState g_level_state_l02;
extern CheckpointState g_level_checkpoint_l02;
extern int g_current_map_index __attribute__((sda));
extern u8 g_moby_nibble_table[];

/* Updates a lift that carries one object up, drops it and tracks its height. */
void capture_lift_update_pal(Moby *object)
{
    CaptureState *state=object->pvars;
    if (state->child && moby_is_state_six(state->child)) {
        unsigned short id;
        u8 *bits;
        g_level_state_l02.mobys.gone[*(short *)(state->child+0xB2)]=0;
        g_level_checkpoint_l02.mobys.gone[*(short *)(state->child+0xB2)]=0;
        id=*(unsigned short *)(state->child+0xB2);
        bits=&g_moby_nibble_table[((short)id>>1)+(g_current_map_index<<10)];
        {
            u8 value=*bits;
            u8 low=value&0xF8;
            u8 high=value&0x8F;
            value=!(id&1)?low:high;
            *bits=value;
        }
        state->child=0;
        state->speed=0;
    }
    switch (object->state) {
    case 0:
        state->child=0;
        state->speed=0;
        moby_set_state(object,1,-1);
        if(object->next_seq) anim_start_blended(object,0,0,6);
        return;
    case 2:
        if (flag_set_first_pending(object)) {
            if(object->next_seq!=1) anim_start_blended(object,1,0,6);
            object->anim_speed=1;
        }
        if (!state->child) {
            moby_set_state(object,4,-1);
            return;
        }
        ((Moby *)state->child)->position[2]+=state->speed;
        ((Moby *)state->child)->rot[2]=FastAddRotations(((Moby *)state->child)->rot[2],state->turn);
        if (!(object->anim_flags&2)) return;
        moby_set_state(object,3,-1);
        return;
    case 3:
        if (flag_set_first_pending(object)) object->anim_speed=0;
        if (!state->child) {
            moby_set_state(object,4,-1);
            return;
        }
        {
            u8 *data=((Moby *)state->child)->pvars;
            ((Moby *)state->child)->position[2]+=state->speed;
            ((Moby *)state->child)->rot[2]=FastAddRotations(((Moby *)state->child)->rot[2],state->turn);
            *(int *)(data+0xAC)=2;
            if (!(((Moby *)state->child)->position[2]>object->position[2]+0.2f)) return;
            *(int *)(data+0xAC)=8;
        }
        moby_set_state(object,4,-1);
        return;
    case 4:
        if (flag_set_first_pending(object)) {
            if(object->next_seq!=2) anim_start_blended(object,2,0,6);
            object->anim_speed=1;
        }
        if (!(object->anim_flags&2)) return;
        if (state->child) state->height=((Moby *)state->child)->position[2];
        moby_set_state(object,1,-1);
        if(object->next_seq) anim_start_blended(object,0,0,6);
        return;
    case 1:
        if (!state->child) return;
        if (((Moby *)state->child)->position[2]==state->height)
            *(int *)(((Moby *)state->child)->pvars+0xAC)=2;
        else
            state->height=((Moby *)state->child)->position[2];
        return;
    }
}
