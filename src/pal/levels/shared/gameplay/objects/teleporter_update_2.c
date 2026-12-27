#include "common.h"
#include "pvars/teleporter.h"
#include "pal_units.h"
#include "game/hero.h"
#include "game/render.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/gameplay.h"

#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"


typedef void (*DrawCallback)(void *);
extern void hud_show_message_for_state_pal(u8 *);
extern void DrawAnimatedEffectQuads_pal(u8 *);
extern int coll_sweep_from_object(void *,float,float *,int,float,float,int,int,int);
extern int hero_set_move_state_l00_pal(int,int);
extern void hero_reset_position_and_direction_pal(void *,void *,int,int);
extern void load_scene_chunk_pal(int,int);
extern int g_current_map_index MACRO_ADDR;
extern u8 g_moby_group_flags[];
extern int g_notice_owner_l02 __attribute__((sda));
extern Moby *g_moby_pool_start_l02 MACRO_ADDR;
extern float g_teleporter_orbit_speed __attribute__((sda));
extern float g_teleporter_orbit_accel __attribute__((sda));
extern float g_teleporter_orbit_rate_limit __attribute__((sda));

/* Run the control's activation, orbit and captured-object transition states. */
void teleporter_update_l02_pal(Moby *object)
{
    TeleporterVars *state=object->pvars;
    u8 **slot;
    int left,answer;
    Vec4 position;
    switch(object->state) {
    case 0:
        object->update_dist=0xFF;object->state=1;
        SpawnOrbitingChildren(object);
        teleporter_update_orbiting_children(object);
        break;
    case 1:
        if(state->key>=0 && !(g_moby_group_flags[state->key+g_current_map_index*16]&0x80)) {
            object->collision=0;
            object->flags=(object->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
            slot=&state->door_moby;left=2;
            do {
                *(u16 *)(*slot+0x34)|=0x41;
                *(u16 *)(*slot+0x34)&=0xEFFF;
                *(int *)(*slot+0x98)=0;
                slot++;
            } while(--left>=0);
            break;
        }
        object->flags=(object->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
        object->collision=object->pclass->collision;
        slot=&state->door_moby;left=2;
        do {
            *(u16 *)(*slot+0x34)&=0xFFBE;
            *(u16 *)(*slot+0x34)|=0x1000;
            *(int *)(*slot+0x98)=((Moby *)*slot)->pclass->collision;
            slot++;
        } while(--left>=0);
        if(state->primary!=-1 && g_hero.ground_moby==object) {
            if(g_hero.air_frames) break;
            hud_show_message_for_state_pal(object);
            if((g_pad_state.pressed&PAD_TRIANGLE) && g_notice_owner_l02==11) {
                PlayMobySound(0,0,object);
                object->state=2;state->rate_a=0;state->rate_b=0;
                hero_start_target_state((VecQuad *)object->position,0,object->rot[2]);
                coll_sweep_from_object(object,1.5f,object->position,0x10000,20.0f,1.0f,0,1,0);
            }
        }
        break;
    case 2:
        object->flags=(object->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
        object->collision=object->pclass->collision;
        slot=&state->door_moby;left=2;
        do {
            *(u16 *)(*slot+0x34)&=0xFFBE;*(u16 *)(*slot+0x34)|=0x1000;
            *(int *)(*slot+0x98)=((Moby *)*slot)->pclass->collision;slot++;
        } while(--left>=0);
        answer=hero_get_target_state_kind();
        if(state->distance<1.0f) {
            math_step_value_toward_target(&state->distance,&state->rate_a,1.0f,g_teleporter_orbit_speed*PAL_ACCEL(PER_SEC_SQ(1)),g_teleporter_orbit_accel*PAL_ACCEL(PER_SEC_SQ(1)),g_teleporter_orbit_rate_limit*PAL_SPEED(PER_SEC(1)));
        } else if(state->open_amount<1.0f) {
            math_step_value_toward_target(&state->open_amount,&state->rate_b,1.0f,g_teleporter_orbit_speed*PAL_ACCEL(PER_SEC_SQ(1)),g_teleporter_orbit_accel*PAL_ACCEL(PER_SEC_SQ(1)),g_teleporter_orbit_rate_limit*PAL_SPEED(PER_SEC(1)));
        } else if(g_notice_owner_l02!=11 || !(state->distance>0.25f)) {
            if(answer==2) {hero_set_move_state_l00_pal(HERO_STATE_STAND_STILL,1);state->unk_34=1.95f;object->state=3;}
            else if(answer==0) object->state=4;
        }
        teleporter_update_orbiting_children(object);
        break;
    case 3: {
        u8 *data;
        Moby *actor;
        object->flags=(object->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
        object->collision=object->pclass->collision;
        slot=&state->door_moby;left=2;
        do {
            *(u16 *)(*slot+0x34)&=0xFFBE;*(u16 *)(*slot+0x34)|=0x1000;
            *(int *)(*slot+0x98)=((Moby *)*slot)->pclass->collision;slot++;
        } while(--left>=0);
        if(state->unk_34!=0.0f) {
            gfx_add_draw_callback_first((DrawCallback)DrawAnimatedEffectQuads_pal,object);
            ApproachValue(&state->unk_34,0,PAL_SPEED(PER_SEC(4)));
            break;
        }
            g_hero.hide_hero=1;
            if(state->unk_38>=0) {moby_set_state(object,5,-1);break;}
            {
                actor=&g_moby_pool_start_l02[state->primary];
                if(state->secondary!=-1 && (g_moby_group_flags[state->secondary_key+g_current_map_index*16]&0x80)) actor=&g_moby_pool_start_l02[state->secondary];
                data=actor->pvars;
                qcopy(&position,actor->position);position.f[2]+=0.2f;
                hero_reset_position_and_direction_pal(&position,actor->rot,0,1);
                actor->state=4;
                *(float *)(data+0x34)=0;*(float *)(data+0x28)=0;*(float *)(data+0x2C)=0;
                *(float *)(data+0x20)=1;*(float *)(data+0x24)=1;
                PlayMobySound(1,0,actor);
                object->state=1;state->distance=0;state->open_amount=0;state->rate_a=0;state->rate_b=0;state->unk_34=1.95f;
                teleporter_update_orbiting_children(object);
            }
        break;
    }
    case 4:
        flag_set_first_pending(object);
        object->flags=(object->flags&~(MOBY_HIDDEN | MOBY_NO_ANIM))|0x1000;
        object->collision=object->pclass->collision;
        slot=&state->door_moby;left=2;
        do {
            *(u16 *)(*slot+0x34)&=0xFFBE;*(u16 *)(*slot+0x34)|=0x1000;
            *(int *)(*slot+0x98)=((Moby *)*slot)->pclass->collision;slot++;
        } while(--left>=0);
        if(state->unk_34<1.95f) {
            gfx_add_draw_callback_first((DrawCallback)DrawAnimatedEffectQuads_pal,object);
            ApproachValue(&state->unk_34,1.95f,PAL_SPEED(PER_SEC(4)));
        } else {
            if(state->open_amount>0.0f) {
                math_step_value_toward_target(&state->open_amount,&state->rate_a,PAL_SPEED(0.0f),g_teleporter_orbit_speed*PAL_ACCEL(PER_SEC_SQ(1)),g_teleporter_orbit_accel*PAL_ACCEL(PER_SEC_SQ(1)),g_teleporter_orbit_rate_limit*PAL_SPEED(PER_SEC(1)));
            } else if(state->distance>0.0f) {
                math_step_value_toward_target(&state->distance,&state->rate_b,PAL_SPEED(0.0f),g_teleporter_orbit_speed*PAL_ACCEL(PER_SEC_SQ(1)),g_teleporter_orbit_accel*PAL_ACCEL(PER_SEC_SQ(1)),g_teleporter_orbit_rate_limit*PAL_SPEED(PER_SEC(1)));
            } else object->state=1;
        }
        teleporter_update_orbiting_children(object);
        break;
    case 6:
        if(flag_set_first_pending(object)) {
            state->open_amount=1;state->distance=1;teleporter_update_orbiting_children(object);state->opacity=0;
        }
        state->opacity+=0.02f;g_hero.hide_hero=1;
        if(state->opacity>=1.2f) {
            hero_start_loader_state(0);object->state=4;
            state->rate_a=0;state->rate_b=0;state->unk_34=0;state->distance=1;state->open_amount=1;
            PlayMobySound(1,0,object);
        }
        gfx_add_draw_callback_third((DrawCallback)math_store_clamped_complement,object);
        break;
    case 5: {
        Moby *actor;
        if(flag_set_first_pending(object)) state->opacity=1;
        state->opacity-=0.02f;g_hero.hide_hero=1;
        if(state->opacity<=-0.2f) {
            actor=&g_moby_pool_start_l02[state->primary];
            actor->state=6;object->state=1;state->unk_34=1.95f;
            state->distance=0;state->open_amount=0;state->rate_a=0;state->rate_b=0;
            if(state->variant>=0) load_scene_chunk_pal(state->unk_38,state->variant);
            else load_scene_chunk_pal(state->unk_38,0);
            qcopy(&position,actor->position);position.f[2]+=0.2f;
            hero_reset_position_and_direction_pal(&position,actor->rot,0x6F,1);
            teleporter_update_orbiting_children(object);
            moby_set_state(object,1,-1);
        }
        gfx_add_draw_callback_third((DrawCallback)math_store_clamped_complement,object);
        break;
    }
    }
{
    u8 **child=&state->door_moby;
    int count=2;
    do {
        if(*child) {
            int flags=*(u16 *)(*child+0x34);
            int inherited=object->flags&0x80;
            flags &= 0xFF7F;
            *(u16 *)(*child+0x34)=flags+inherited;
        }
        child++;
    } while(--count>=0);
}
}
