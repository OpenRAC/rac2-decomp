/* morphoray_update_pal, the PAL copy of MorphorayUpdate: the same C, where the frame counts 40, 15, 30 and 20 become 33, 12, 25 and 17, 0.016666668f becomes 0.020000001f, the time compared with and stored in best takes the 50 Hz scale, and five callees take their PAL names. */
#include "common.h"
#include "moby_classes.h"
#include "structs/usage_stat.h"
#include "structs/camera.h"
#include "pal_frames.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "structs/point_light.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/render.h"
#include "game/animation.h"
#include "structs/moby_blocks.h"

typedef struct { float pos[4]; char *target; float total, left; short timer, seen;
    char pad20[0x44-0x20]; int delay; float yaw,pitch; } Ray;
extern UsageStat g_statistics_table[];
typedef struct { unsigned char pad0[0x10]; unsigned char current; unsigned char pad11[0x48-0x11]; unsigned char equipped; } Inventory;
extern CameraSystem g_camera_l00;
extern PointLight g_point_lights_l00[];
extern int g_frame_counter MACRO_ADDR, g_current_map_index MACRO_ADDR;
extern unsigned char g_item_enabled_flags[ITEM_SPIDERBOT_GLOVE] __attribute__((sda));
extern int g_sheepinator_light_2_l00 MACRO_ADDR;
extern int g_sheepinator_light_timer_2_l00 MACRO_ADDR;
extern int g_sheepinator_sound_2_l00 MACRO_ADDR;

extern int g_sheepinator_shot_counter __attribute__((sda));
extern float g_sheepinator_drain_rate_2_l00 __attribute__((sda));
extern float g_sheepinator_gauge_fraction __attribute__((sda));
extern int g_sheepinator_beam_reset_2_l00 __attribute__((sda));
extern int g_scene_trigger_flag_l00;
extern void anim_start_blended_pal(void *,int,int,int);
extern s32 hero_set_move_state_l00_pal(int,int);
extern char *sheepinator_find_target(void *,void *,void *,void *);
extern void value_set_entry_by_index_pal(int,int);
extern void *dark_sheep_spawn_from_object_pal(void *);
extern void sheepinator_update_beam_shape_pal(void *);
extern int gfx_add_point_light(void *,float,float,unsigned int);

/* Updates the Black Sheepinator (moby class 3757): while the button is held, it fires the beam, locks onto a target and turns it into a sheep when the charge runs out. (PAL: 50 Hz timings) */
void morphoray_update_pal(Moby *object)
{
    Vec4A offset;
    Vec4A direction;
    Vec4A matrix[3];
    Vec4A basis[4];
    Ray *state=object->pvars;
    char *target;
    TargetInfo *info; PointLight *entry;
    int special=0;
    float rate, value;
    int index;
    int boosted;
    int near;
    if (g_hero.items[0].state==HERO_ITEM_RELEASED) special=1;
    if (!object->state) {
        object->state=1;
        g_sheepinator_light_2_l00=-1;
        g_sheepinator_sound_2_l00=-1;
        g_sheepinator_light_timer_2_l00=0;
    }
    /* RAC1 also gates the beam on near; here nothing reads it, so only the call survives. */
    near=1;
    if (!object->next_seq && moby_get_anim_value(object)<6.0f) near=0;
    {
    int permitted=1;
    if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON) { if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) permitted=0; }
    else g_hero.weapon_cooldown=33;
    FastDecTimer(&state->timer);
    if ((unsigned int)g_hero.state.control_mode<2 && (g_pad_state.held&g_hero.items[0].button_mask) && permitted) {
        if (object->next_seq!=2) anim_start_blended_pal(object,2,0,0);
        if (!state->seen) {
            state->seen=1;
            if (g_statistics_table[72].count<65535) g_statistics_table[72].count++;
            if ((unsigned int)(PAL_FRAMES(g_frame_counter))>g_statistics_table[72].last_time) g_statistics_table[72].last_time=PAL_FRAMES(g_frame_counter);
            g_statistics_table[72].level_mask = (g_statistics_table[72].level_mask | (1<<g_current_map_index)) | 0x80000000;
        }
        if (!state->timer) state->timer=12;
        *(VecQuad *)&offset=0;
        offset.x=0.15f; offset.y=-1.0f; offset.z=0.06f; offset.w=1.0f;
        matrix_mul_vec3(&offset,&offset,object->rot_rows);
        FastVecAdd(state,object->position,&offset);
        if (g_hero.state.current==HERO_STATE_LOOK) hero_set_move_state_l00_pal(HERO_STATE_LOOK_WITH_WEAPON,1);
        *(VecQuad *)&direction=0;
        if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON && (g_hero.moby->flags&1)) {
            copy_matrix3x4(matrix,&g_camera_l00);
            matrix_from_basis_rows(basis,matrix);
            direction.z=1.0f;
            transform_vector(&direction,&direction,basis);
        } else if (g_hero.item_near_wall==1) FastVecScale(&direction,object->rot_rows[1],-1.0f);
        else {
            direction.x=1.0f;
            matrix_mul_vec3(&direction,&direction,g_hero.basis);
        }
        state->yaw=fast_arc_tan(direction.x,direction.y);
        value=vec_length_xy(&direction);
        state->pitch=fast_arc_tan(value,direction.z);
        vec_copy(matrix, state);
        target=sheepinator_find_target(object,matrix,&state->yaw,&state->pitch);
        fast_dec_word_timer(&state->delay);
        if (state->target) {
            if (*(unsigned char *)((u8 *)state->target + 0x20)==MOBY_FREE) goto clear_target;
            if (*(unsigned char *)((u8 *)state->target + 0x20)==MOBY_DELETED) {
clear_target:
                state->target=0; state->delay=0;
            }
        }
        if (target || state->delay) {
            if (target) {
                info=moby_get_target_info(target);
                if (target!=state->target && !state->delay) {
                    state->target=target;
                    state->total=IntToFloat(info->max_health);
                    state->left=info->health;
                    state->delay=25;
                    if (state->total<=1.0f) state->left=0;
                }
            }
            {
            Inventory *inventory=(Inventory *)g_item_slot_to_record;
            WeaponRow *upgrades=(WeaponRow *)&g_weapon_table_l00[0].is_weapon;
            rate=1.0f;
            if (upgrades[inventory->equipped].level) rate=1.33f;
            boosted=upgrades[inventory->current].is_weapon!=0 && upgrades[inventory->current].level==3;
            }
            g_sheepinator_drain_rate_2_l00=boosted?50.0f:12.5f;
            state->left-=g_sheepinator_drain_rate_2_l00*(rate*0.020000001f);
            if (state->left<0.0f) state->left=0.0f;
            g_sheepinator_gauge_fraction=state->left/state->total;
        } else g_sheepinator_gauge_fraction=1.0f;
        gauge_popup_show(1,0x60000000,0,g_sheepinator_gauge_fraction);
        if (state->target && state->left<=0.0f) {
            int oclass=*(short *)((u8 *)state->target + 0xaa);
            if (g_current_map_index==LEVEL_TODANO && oclass==MOBY_CLASS_MUTANT_TEST_SQUIRREL) {
                if (++g_sheepinator_shot_counter>=16 && !g_item_enabled_flags[ITEM_CHOPPER]) {
                    g_item_enabled_flags[ITEM_CHOPPER]=1; snd_play_from_global_bank(1,0,0); value_set_entry_by_index_pal(4659,-1); g_scene_trigger_flag_l00=1;
                }
            }
            PlayMobySound(3,0,object);
            dark_sheep_spawn_from_object_pal(state->target); state->target=0;
        }
        sheepinator_update_beam_shape_pal(object);
        if (g_sheepinator_light_2_l00==-1) g_sheepinator_light_2_l00=gfx_add_point_light(object->position,7.5f,0.0f,0x207f7f);
        if (g_sheepinator_light_2_l00>=0) {
            g_sheepinator_light_timer_2_l00=17;
            vec_scale_to_length(matrix,object->rot_rows[1],-0.5f);
            FastVecAdd(&matrix[1],state,matrix);
            { PointLight *light=&g_point_lights_l00[g_sheepinator_light_2_l00];
            float x=matrix[1].x, y=matrix[1].y, z=matrix[1].z; light->position[0]=x; light->position[1]=y; light->position[2]=z; light->radius=7.5f; }
        }
        if (!snd_is_voice_playing_for_owner(object,g_sheepinator_sound_2_l00)) g_sheepinator_sound_2_l00=PlayMobySound(1,4,object);
    } else {
        state->target=0; state->seen=0; state->delay=0; g_sheepinator_beam_reset_2_l00=1;
        if (g_sheepinator_light_2_l00>=0) {
            vec_scale_to_length(&offset,object->rot_rows[1],-0.5f);
            FastVecAdd(&direction,state,&offset);
            entry=&g_point_lights_l00[g_sheepinator_light_2_l00];
            { float x=direction.x, y=direction.y, z=direction.z; entry->position[0]=x; entry->position[1]=y; entry->position[2]=z; entry->radius=7.5f; }
            value=IntToFloat(g_sheepinator_light_timer_2_l00)*0.05f;
            entry=&g_point_lights_l00[g_sheepinator_light_2_l00];
            entry->red=value; entry->green=value; entry->blue=value*0.25f;
            if (fast_dec_word_timer(&g_sheepinator_light_timer_2_l00)) { gfx_free_point_light(g_sheepinator_light_2_l00); g_sheepinator_light_2_l00=-1; }
        }
    if (g_sheepinator_light_2_l00>=0 && !g_sheepinator_light_timer_2_l00) { gfx_free_point_light(g_sheepinator_light_2_l00); g_sheepinator_light_2_l00=-1; }
    index=g_sheepinator_sound_2_l00;
    if (index>=0) {
        if (index!=-1 && (char *)g_sound_state.voices[index].moby==object && g_sound_state.voices[index].state) snd_stop_voice(index);
        g_sheepinator_sound_2_l00=-1;
    }
    if (object->anim_flags&2) anim_start_blended_with_flags(object,1,0,1,0);
    }
    }
    if (special && g_sheepinator_light_2_l00>=0) { gfx_free_point_light(g_sheepinator_light_2_l00); g_sheepinator_light_2_l00=-1; }
}
