/* MorphorayUpdate_us2, the USA v2.00 copy of MorphorayUpdate: the same C, where rename hero_l00_set_move_state becomes hero_l00_set_move_state_us2; rename msg_box_show_short_text_id becomes value_set_entry_by_index_us2; rename dark_sheep_spawn_from_object becomes dark_sheep_spawn_from_object_us2. */
#include "common.h"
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
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/render.h"
#include "structs/moby_blocks.h"
#include "pvars/sheepinator.h"

typedef struct { char pad[0x360]; unsigned short kills, pad362; unsigned int best, levels; } Stats;
typedef struct { float pos[4]; char *target; float total, left; short timer, seen;
    char pad20[0x44-0x20]; int delay; float yaw,pitch; } Ray;
extern Stats g_statistics_table;
typedef struct { unsigned char pad0[0x10]; unsigned char current; unsigned char pad11[0x48-0x11]; unsigned char equipped; } Inventory;
extern char g_camera_l00_state[];
extern PointLight g_light_table[];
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
extern s32 hero_l00_set_move_state_us2(int,int);
extern char *sheepinator_find_target(void *,void *,void *,void *);
extern void value_set_entry_by_index_us2(int,int);
extern void *dark_sheep_spawn_from_object_us2(void *);
extern void sheepinator_update_beam_shape(void *);
extern int gfx_add_point_light(void *,float,float,unsigned int);

/* Updates the Morphoray: while fired it aims the beam, drains the target's gauge and turns it into a dark sheep when empty, and runs the beam light and sound (US2 copy of MorphorayUpdate). */
void MorphorayUpdate_us2(Moby *morphoray)
{
    Vec4A offset;
    Vec4A direction;
    Vec4A matrix[3];
    Vec4A basis[4];
    SheepinatorVars *beam=morphoray->pvars;
    char *target;
    TargetInfo *info; PointLight *entry;
    int special=0;
    float rate, value;
    int index;
    int boosted;
    int near;
    if (g_hero.items[0].state==HERO_ITEM_RELEASED) special=1;
    if (!morphoray->state) {
        morphoray->state=1;
        g_sheepinator_l00_light_2=-1;
        g_sheepinator_l00_sound_2=-1;
        g_sheepinator_l00_light_timer_2=0;
    }
    /* RAC1 also gates the beam on near; here nothing reads it, so only the call survives. */
    near=1;
    if (!morphoray->next_seq && moby_get_anim_value(morphoray)<6.0f) near=0;
    {
    Hero *player = &g_hero;
    int permitted=1;
    if (player->state.current==HERO_STATE_LOOK_WITH_WEAPON) { if (!fast_dec_word_timer((int *)&player->weapon_cooldown)) permitted=0; }
    else g_hero.weapon_cooldown=40;
    FastDecTimer(&beam->unk_1C);
    if ((unsigned int)g_hero.state.control_mode<2 && (g_pad_pressed_flags&g_hero.items[0].button_mask) && permitted) {
        if (morphoray->next_seq!=2) anim_start_blended(morphoray,2,0,0);
        if (!beam->seen) {
            beam->seen=1;
            if (g_statistics_table.kills<65535) g_statistics_table.kills++;
            if ((unsigned int)g_frame_counter>g_statistics_table.best) g_statistics_table.best=g_frame_counter;
            g_statistics_table.levels = (g_statistics_table.levels | (1<<g_current_map_index)) | 0x80000000;
        }
        if (!beam->unk_1C) beam->unk_1C=15;
        *(VecQuad *)&offset=0;
        offset.x=0.15f; offset.y=-1.0f; offset.z=0.06f; offset.w=1.0f;
        matrix_mul_vec3(&offset,&offset,morphoray->rot_rows);
        FastVecAdd(beam,morphoray->position,&offset);
        if (g_hero.state.current==HERO_STATE_LOOK) hero_l00_set_move_state_us2(HERO_STATE_LOOK_WITH_WEAPON,1);
        *(VecQuad *)&direction=0;
        if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON && (g_hero.moby->flags&1)) {
            copy_matrix3x4(matrix,g_camera_l00_state);
            matrix_from_basis_rows(basis,matrix);
            direction.z=1.0f;
            transform_vector(&direction,&direction,basis);
        } else if (g_hero.item_near_wall==1) FastVecScale(&direction,morphoray->rot_rows[1],-1.0f);
        else {
            direction.x=1.0f;
            matrix_mul_vec3(&direction,&direction,(g_hero.basis));
        }
        beam->aim_x=fast_arc_tan(direction.x,direction.y);
        value=vec_length_xy(&direction);
        beam->aim_y=fast_arc_tan(value,direction.z);
        *(VecQuad *)matrix=*(VecQuad *)beam;
        target=sheepinator_find_target(morphoray,matrix,&beam->aim_x,&beam->aim_y);
        fast_dec_word_timer(&beam->delay);
        if (beam->owner) {
            if (*(unsigned char *)((u8 *)beam->owner + 0x20)==254) goto clear_target;
            if (*(unsigned char *)((u8 *)beam->owner + 0x20)==253) {
clear_target:
                beam->owner=0; beam->delay=0;
            }
        }
        if (target || beam->delay) {
            if (target) {
                info=moby_get_target_info(target);
                if (target!=beam->owner && !beam->delay) {
                    beam->owner=target;
                    beam->total=IntToFloat(info->max_health);
                    beam->left=info->health;
                    beam->delay=30;
                    if (beam->total<=1.0f) beam->left=0;
                }
            }
            {
            Inventory *inventory=(Inventory *)g_item_slot_to_record;
            WeaponRow *upgrades=(WeaponRow *)&g_weapon_l00_table[0].is_weapon;
            rate=1.0f;
            if (upgrades[inventory->equipped].level) rate=1.33f;
            boosted=upgrades[inventory->current].is_weapon!=0 && upgrades[inventory->current].level==3;
            }
            g_sheepinator_l00_drain_rate_2=boosted?50.0f:12.5f;
            beam->left-=g_sheepinator_l00_drain_rate_2*(rate*0.016666668f);
            if (beam->left<0.0f) beam->left=0.0f;
            g_sheepinator_gauge_fraction=beam->left/beam->total;
        } else g_sheepinator_gauge_fraction=1.0f;
        gauge_popup_show(1,0x60000000,0,g_sheepinator_gauge_fraction);
        if (beam->owner && beam->left<=0.0f) {
            int target_class=*(short *)((u8 *)beam->owner + 0xaa);
            if (g_current_map_index==12 && target_class==MOBY_CLASS_MUTANT_TEST_SQUIRREL) {
                if (++g_sheepinator_shot_counter>=16 && !g_item_enabled_flags[ITEM_CHOPPER]) {
                    g_item_enabled_flags[ITEM_CHOPPER]=1; snd_play_from_global_bank(1,0,0); value_set_entry_by_index_us2(4659,-1); g_collection_progress_flag=1;
                }
            }
            PlayMobySound(3,0,morphoray);
            dark_sheep_spawn_from_object_us2(beam->owner); beam->owner=0;
        }
        sheepinator_update_beam_shape(morphoray);
        if (g_sheepinator_l00_light_2==-1) g_sheepinator_l00_light_2=gfx_add_point_light(morphoray->position,7.5f,0.0f,0x207f7f);
        if (g_sheepinator_l00_light_2>=0) {
            g_sheepinator_l00_light_timer_2=20;
            vec_scale_to_length(matrix,morphoray->rot_rows[1],-0.5f);
            FastVecAdd(&matrix[1],beam,matrix);
            { PointLight *light=&g_light_table[g_sheepinator_l00_light_2];
            float x=matrix[1].x, y=matrix[1].y, z=matrix[1].z; light->position[0]=x; light->position[1]=y; light->position[2]=z; light->radius=7.5f; }
        }
        if (!snd_is_voice_playing_for_owner(morphoray,g_sheepinator_l00_sound_2)) g_sheepinator_l00_sound_2=PlayMobySound(1,4,morphoray);
    } else {
        beam->owner=0; beam->seen=0; beam->delay=0; g_sheepinator_l00_beam_reset_2=1;
        if (g_sheepinator_l00_light_2>=0) {
            vec_scale_to_length(&offset,morphoray->rot_rows[1],-0.5f);
            FastVecAdd(&direction,beam,&offset);
            entry=&g_light_table[g_sheepinator_l00_light_2];
            { float x=direction.x, y=direction.y, z=direction.z; entry->position[0]=x; entry->position[1]=y; entry->position[2]=z; entry->radius=7.5f; }
            value=IntToFloat(g_sheepinator_l00_light_timer_2)*0.05f;
            entry=&g_light_table[g_sheepinator_l00_light_2];
            entry->red=value; entry->green=value; entry->blue=value*0.25f;
            if (fast_dec_word_timer(&g_sheepinator_l00_light_timer_2)) { gfx_free_point_light(g_sheepinator_l00_light_2); g_sheepinator_l00_light_2=-1; }
        }
    if (g_sheepinator_l00_light_2>=0 && !g_sheepinator_l00_light_timer_2) { gfx_free_point_light(g_sheepinator_l00_light_2); g_sheepinator_l00_light_2=-1; }
    index=g_sheepinator_l00_sound_2;
    if (index>=0) {
        if (index!=-1 && (char *)g_sound_state.voices[index].moby==morphoray && g_sound_state.voices[index].state) snd_stop_voice(index);
        g_sheepinator_l00_sound_2=-1;
    }
    if (morphoray->anim_flags&2) anim_start_blended_with_flags(morphoray,1,0,1,0);
    }
    }
    if (special && g_sheepinator_l00_light_2>=0) { gfx_free_point_light(g_sheepinator_l00_light_2); g_sheepinator_l00_light_2=-1; }
}
