#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/camera.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/ship_item.h"
#include "game/save.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
/* ship_update_target_lock_pal, the PAL copy of ship_update_target_lock: the same C, with the chosen limit scaled to 50 Hz. */
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShipVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 next_target;
    /* 0x18 */ s32 target;
    /* 0x1C */ s32 unk_1C;
} ShipVars;

extern void *ship_find_lock_target(void *,void *,void *);
extern ShipItem g_ship_items_l05[];
extern int g_ship_lock_duration_alt __attribute__((sda)),g_ship_lock_duration_normal __attribute__((sda));
extern float g_ship_lock_angle_limit __attribute__((sda));
extern int g_level_frame_count_l05;
extern CameraSystem g_camera_l05;
/* Updates the ship's missile lock-on: keeps or drops the current target and counts how long it has been locked, up to a limit (PAL: 50 Hz). */
void ship_update_target_lock_pal(Moby *object)
{
    float delta[4];
    ShipVars *state=object->pvars;
 int index=slot_find_active_in_chain(SHIP_ITEM_MISSILE);
    int limit;
    Moby *target;
    TargetInfo *health;
    float length,dot;
    if(index<0 || g_ship_items_l05[index].ammo<=0) {
        state->target=0; state->next_target=0; state->unk_1C=0;
        return;
    }
    limit=PAL_FRAMES(g_ship_items_l05[SHIP_ITEM_MISSILE_2].is_active?g_ship_lock_duration_alt:g_ship_lock_duration_normal);
    target=(char *)state->target;
    if(!target) {
        char *next_target;
        object->collision=0;
        next_target=ship_find_lock_target((char *)state+0x20,0,(void *)state->next_target);
        object->collision=object->pclass->collision;
        if(next_target==(char *)state->next_target) {
            if(++state->unk_1C<=limit) return;
            state->unk_1C=limit;
            goto clamp;
        }
        *(char * *)&state->next_target=next_target;
    } else {
        {
            if ((u8)target->state == 0xfe) goto invalid;
            if ((u8)target->state == 0xfd) goto invalid;
            health=moby_get_target_info(target);
            if(health && health->health<=0.0f) {
                invalid:
                state->unk_1C=state->target=0; return;
            }
            FastVecSub(delta,(char *)state->target+0x10,object->position);
            length=FastVecLength(delta);
            dot=FastVecDot(object->rot_rows,delta);
            if(length==0.0f) goto zero_length;
            {
                object->collision=0;
                if(math_fabs((PI / 2)-FastArcSin(dot/length))>g_ship_lock_angle_limit*DEG(1) ||
                   (g_level_frame_count_l05%5==0 && CollLine((char *)g_camera_l05.pos,(char *)state->target+0x10,16,(void *)state->target,0))) {
                    state->target=0; state->next_target=0; state->unk_1C=0;
                } else { if(++state->unk_1C>limit) state->unk_1C=limit; }
                object->collision=object->pclass->collision;
            }
        }
        goto clamp;
zero_length:
        state->target=0;
        state->next_target=0;
    }
    state->unk_1C=0;
clamp:
    if(state->unk_1C>limit) state->unk_1C=limit;
}
