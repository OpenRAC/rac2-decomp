/* func_PAL_L00_0040A210, the PAL copy of func_L00_00405808: the same C, where the frame counts 40, 15, 30 and 20 become 33, 12, 25 and 17, 0.016666668f becomes 0.020000001f, the time compared with and stored in best takes the 50 Hz scale, and five callees take their PAL names. */
#include "common.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"

typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vec;
typedef struct { char pad[0x360]; unsigned short kills, pad362; unsigned int best, levels; } Stats;
typedef struct { int present; unsigned char type; char pad[219]; } Upgrade;
typedef struct { float color[4]; float pos[3]; float radius; } Light;
typedef struct { float pos[4]; char *target; float total, left; short timer, seen;
    char pad20[0x44-0x20]; int delay; float yaw,pitch; } Ray;
extern Stats g_statistics_table;
typedef struct { unsigned char pad0[0x10]; unsigned char current; unsigned char pad11[0x48-0x11]; unsigned char equipped; } Inventory;
extern u8 g_item_slot_to_record[];
extern SoundVoices g_sound_state;
extern WeaponRow g_weapon_l00_table[];
extern char g_camera_l00_state[];
extern Light g_light_table[];
extern int g_frame_counter MACRO_ADDR, g_current_map_index MACRO_ADDR;
extern unsigned char g_item_enabled_flags[ITEM_SPIDERBOT_GLOVE] __attribute__((sda));
extern int g_pad_pressed_flags __attribute__((nosda));
extern int g_sheepinator_l00_light_2 MACRO_ADDR;
extern int g_sheepinator_l00_light_timer_2 MACRO_ADDR;
extern int g_sheepinator_l00_sound_2 MACRO_ADDR;

extern int g_sheepinator_shot_counter __attribute__((sda));
extern float g_sheepinator_l00_drain_rate_2 __attribute__((sda));
extern float g_sheepinator_gauge_fraction __attribute__((sda));
extern int g_sheepinator_l00_beam_reset_2 __attribute__((sda));
extern int g_collection_progress_flag;
extern float moby_get_anim_value(void *);
extern int fast_dec_word_timer(void *);
extern int FastDecTimer(void *);
extern void anim_start_blended_pal(void *,int,int,int);
extern void matrix_mul_vec3(void *,void *,void *);
extern void FastVecAdd(void *,void *,void *);
extern s32 hero_l00_set_move_state_pal(int,int);
extern void copy_matrix3x4(void *,void *);
extern void matrix_from_basis_rows(void *,void *);
extern void transform_vector(void *,void *,void *);
extern void FastVecScale(void *,void *,float);
extern float fast_arc_tan(float,float);
extern float vec_length_xy(void *);
extern char *sheepinator_find_target(void *,void *,void *,void *);
extern char *moby_get_private_value_0(void *);
extern float IntToFloat(int);
extern void gauge_popup_show(int,int,int,float);
extern int snd_play_from_global_bank(int,int,void *);
extern void value_set_entry_by_index_pal(int,int);
extern int PlayMobySound(int,int,void *);
extern void *dark_sheep_spawn_from_object_pal(void *);
extern void sheepinator_update_beam_shape_pal(void *);
extern int gfx_add_point_light(void *,float,float,unsigned int);
extern void vec_scale_to_length(void *,void *,float);
extern int snd_is_voice_playing_for_owner(void *,int);
extern void gfx_free_point_light(int);
extern void snd_stop_voice(int);
extern void anim_start_blended_with_flags(void *,int,int,int,int);

/* Updates the Black Sheepinator (moby class 3757): while the button is held, it fires the beam, locks onto a target and turns it into a sheep when the charge runs out. (PAL: 50 Hz timings) */
void morphoray_update_pal(Moby *object)
{
    Vec offset;
    Vec direction;
    Vec matrix[3];
    Vec basis[4];
    Ray *state=object->pvars;
    char *target, *info; Light *entry;
    int special=0;
    float rate, value;
    int index;
    int boosted;
    int near;
    if (g_hero.items[0].state==HERO_ITEM_RELEASED) special=1;
    if (!object->state) {
        object->state=1;
        g_sheepinator_l00_light_2=-1;
        g_sheepinator_l00_sound_2=-1;
        g_sheepinator_l00_light_timer_2=0;
    }
    /* RAC1 also gates the beam on near; here nothing reads it, so only the call survives. */
    near=1;
    if (!object->next_seq && moby_get_anim_value(object)<6.0f) near=0;
    {
    Hero *player = &g_hero;
    int permitted=1;
    if (player->state.current==HERO_STATE_LOOK_WITH_WEAPON) { if (!fast_dec_word_timer((int *)&player->weapon_cooldown)) permitted=0; }
    else g_hero.weapon_cooldown=33;
    FastDecTimer(&state->timer);
    if ((unsigned int)g_hero.state.control_mode<2 && (g_pad_pressed_flags&g_hero.items[0].button_mask) && permitted) {
        if (object->next_seq!=2) anim_start_blended_pal(object,2,0,0);
        if (!state->seen) {
            state->seen=1;
            if (g_statistics_table.kills<65535) g_statistics_table.kills++;
            if ((unsigned int)(((s32)(g_frame_counter) * 5 + 2) / 6)>g_statistics_table.best) g_statistics_table.best=((s32)(g_frame_counter) * 5 + 2) / 6;
            g_statistics_table.levels = (g_statistics_table.levels | (1<<g_current_map_index)) | 0x80000000;
        }
        if (!state->timer) state->timer=12;
        *(VecQuad *)&offset=0;
        offset.x=0.15f; offset.y=-1.0f; offset.z=0.06f; offset.w=1.0f;
        matrix_mul_vec3(&offset,&offset,object->rot_rows);
        FastVecAdd(state,object->position,&offset);
        if (g_hero.state.current==HERO_STATE_LOOK) hero_l00_set_move_state_pal(HERO_STATE_LOOK_WITH_WEAPON,1);
        *(VecQuad *)&direction=0;
        if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON && (g_hero.moby->flags&1)) {
            copy_matrix3x4(matrix,g_camera_l00_state);
            matrix_from_basis_rows(basis,matrix);
            direction.z=1.0f;
            transform_vector(&direction,&direction,basis);
        } else if (g_hero.item_near_wall==1) FastVecScale(&direction,object->rot_rows[1],-1.0f);
        else {
            direction.x=1.0f;
            matrix_mul_vec3(&direction,&direction,(g_hero.basis));
        }
        state->yaw=fast_arc_tan(direction.x,direction.y);
        value=vec_length_xy(&direction);
        state->pitch=fast_arc_tan(value,direction.z);
        *(VecQuad *)matrix=*(VecQuad *)state;
        target=sheepinator_find_target(object,matrix,&state->yaw,&state->pitch);
        fast_dec_word_timer(&state->delay);
        if (state->target) {
            if (*(unsigned char *)((u8 *)state->target + 0x20)==254) goto clear_target;
            if (*(unsigned char *)((u8 *)state->target + 0x20)==253) {
clear_target:
                state->target=0; state->delay=0;
            }
        }
        if (target || state->delay) {
            if (target) {
                info=moby_get_private_value_0(target);
                if (target!=state->target && !state->delay) {
                    state->target=target;
                    state->total=IntToFloat(*(short *)((u8 *)info + 4));
                    state->left=*(float *)((u8 *)info + 0);
                    state->delay=25;
                    if (state->total<=1.0f) state->left=0;
                }
            }
            {
            Inventory *inventory=(Inventory *)g_item_slot_to_record;
            Upgrade *upgrades=(Upgrade *)&g_weapon_l00_table[0].is_weapon;
            rate=1.0f;
            if (upgrades[inventory->equipped].type) rate=1.33f;
            boosted=upgrades[inventory->current].present!=0 && upgrades[inventory->current].type==3;
            }
            g_sheepinator_l00_drain_rate_2=boosted?50.0f:12.5f;
            state->left-=g_sheepinator_l00_drain_rate_2*(rate*0.020000001f);
            if (state->left<0.0f) state->left=0.0f;
            g_sheepinator_gauge_fraction=state->left/state->total;
        } else g_sheepinator_gauge_fraction=1.0f;
        gauge_popup_show(1,0x60000000,0,g_sheepinator_gauge_fraction);
        if (state->target && state->left<=0.0f) {
            int oclass=*(short *)((u8 *)state->target + 0xaa);
            if (g_current_map_index==12 && oclass==4020) {
                if (++g_sheepinator_shot_counter>=16 && !g_item_enabled_flags[ITEM_CHOPPER]) {
                    g_item_enabled_flags[ITEM_CHOPPER]=1; snd_play_from_global_bank(1,0,0); value_set_entry_by_index_pal(4659,-1); g_collection_progress_flag=1;
                }
            }
            PlayMobySound(3,0,object);
            dark_sheep_spawn_from_object_pal(state->target); state->target=0;
        }
        sheepinator_update_beam_shape_pal(object);
        if (g_sheepinator_l00_light_2==-1) g_sheepinator_l00_light_2=gfx_add_point_light(object->position,7.5f,0.0f,0x207f7f);
        if (g_sheepinator_l00_light_2>=0) {
            g_sheepinator_l00_light_timer_2=17;
            vec_scale_to_length(matrix,object->rot_rows[1],-0.5f);
            FastVecAdd(&matrix[1],state,matrix);
            { Light *light=&g_light_table[g_sheepinator_l00_light_2];
            float x=matrix[1].x, y=matrix[1].y, z=matrix[1].z; light->pos[0]=x; light->pos[1]=y; light->pos[2]=z; light->radius=7.5f; }
        }
        if (!snd_is_voice_playing_for_owner(object,g_sheepinator_l00_sound_2)) g_sheepinator_l00_sound_2=PlayMobySound(1,4,object);
    } else {
        state->target=0; state->seen=0; state->delay=0; g_sheepinator_l00_beam_reset_2=1;
        if (g_sheepinator_l00_light_2>=0) {
            vec_scale_to_length(&offset,object->rot_rows[1],-0.5f);
            FastVecAdd(&direction,state,&offset);
            entry=&g_light_table[g_sheepinator_l00_light_2];
            { float x=direction.x, y=direction.y, z=direction.z; entry->pos[0]=x; entry->pos[1]=y; entry->pos[2]=z; entry->radius=7.5f; }
            value=IntToFloat(g_sheepinator_l00_light_timer_2)*0.05f;
            entry=&g_light_table[g_sheepinator_l00_light_2];
            entry->color[0]=value; entry->color[1]=value; entry->color[2]=value*0.25f;
            if (fast_dec_word_timer(&g_sheepinator_l00_light_timer_2)) { gfx_free_point_light(g_sheepinator_l00_light_2); g_sheepinator_l00_light_2=-1; }
        }
    if (g_sheepinator_l00_light_2>=0 && !g_sheepinator_l00_light_timer_2) { gfx_free_point_light(g_sheepinator_l00_light_2); g_sheepinator_l00_light_2=-1; }
    index=g_sheepinator_l00_sound_2;
    if (index>=0) {
        if (index!=-1 && (char *)g_sound_state.voices[index].moby==object && g_sound_state.voices[index].state) snd_stop_voice(index);
        g_sheepinator_l00_sound_2=-1;
    }
    if (object->anim_flags&2) anim_start_blended_with_flags(object,1,0,1,0);
    }
    }
    if (special && g_sheepinator_l00_light_2>=0) { gfx_free_point_light(g_sheepinator_l00_light_2); g_sheepinator_l00_light_2=-1; }
}
