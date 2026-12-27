#include "enums/text_id_us2.h"
#include "names.h"
/* MorphorayUpdate_us2, the USA v2.00 copy of MorphorayUpdate: the same C, where rename hero_set_move_state_l00 becomes hero_set_move_state_l00_us2; rename msg_box_show_short_text_id becomes msg_box_show_short_text_id_us2; rename dark_sheep_spawn_from_object becomes dark_sheep_spawn_from_object_us2. */
#include "common.h"
#include "structs/usage_stat.h"
#include "structs/camera.h"
#include "units.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "structs/point_light.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/animation.h"
#include "game/gameplay.h"
#include "game/ui.h"
#include "game/render.h"
#include "structs/moby_blocks.h"
#include "game/particles.h"
#include "pvars/sheepinator_gun.h"
#include "enums/skill_point.h"
#include "structs/gameplay/morphoray_update.h"

extern UsageStat g_statistics_table[];
extern CameraSystem g_camera_l00;
extern PointLight g_point_lights_l00[];
extern int g_frame_counter MACRO_ADDR, g_current_map_index MACRO_ADDR;
extern unsigned char g_skill_points[32] __attribute__((sda));
extern int g_sheepinator_light_2_l00 MACRO_ADDR;
extern int g_sheepinator_light_timer_2_l00 MACRO_ADDR;
extern int g_sheepinator_sound_2_l00 MACRO_ADDR;

extern int g_sheepinator_shot_counter __attribute__((sda));
extern float g_sheepinator_drain_rate_2_l00 __attribute__((sda));
extern float g_sheepinator_gauge_fraction __attribute__((sda));
extern int g_sheepinator_beam_reset_2_l00 __attribute__((sda));
extern int g_scene_trigger_flag_l00;
extern s32 hero_set_move_state_l00_us2(int,int);
extern char *sheepinator_find_target(void *,void *,void *,void *);
extern void msg_box_show_short_text_id_us2(int,int);
extern void *dark_sheep_spawn_from_object_us2(void *);
extern int gfx_add_point_light(void *,float,float,unsigned int);

/* Updates the Morphoray: while fired it aims the beam, drains the target's gauge and turns it into a dark sheep when empty, and runs the beam light and sound (US2 copy of MorphorayUpdate). */
void MorphorayUpdate_us2(Moby *object)
{
    Vec4A offset;
    Vec4A direction;
    Vec4A matrix[3];
    Vec4A basis[4];
    SheepinatorGunVars *beam=object->pvars;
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
    if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON) { if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) permitted=0; }
    else g_hero.weapon_cooldown=40;
    FastDecTimer(&beam->timer);
    if ((unsigned int)g_hero.state.control_mode<2 && (g_pad_state.held&g_hero.items[0].button_mask) && permitted) {
        if (object->next_seq!=2) anim_start_blended(object,2,0,0);
        if (!beam->active) {
            beam->active=1;
            if (g_statistics_table[72].count<65535) g_statistics_table[72].count++;
            if ((unsigned int)g_frame_counter>g_statistics_table[72].last_time) g_statistics_table[72].last_time=g_frame_counter;
            g_statistics_table[72].level_mask = (g_statistics_table[72].level_mask | (1<<g_current_map_index)) | 0x80000000;
        }
        if (!beam->timer) beam->timer=15;
        *(VecQuad *)&offset=0;
        offset.x=0.15f; offset.y=-1.0f; offset.z=0.06f; offset.w=1.0f;
        matrix_mul_vec3(&offset,&offset,object->rot_rows);
        FastVecAdd(beam,object->position,&offset);
        if (g_hero.state.current==HERO_STATE_LOOK) hero_set_move_state_l00_us2(HERO_STATE_LOOK_WITH_WEAPON,1);
        *(VecQuad *)&direction=0;
        if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON && (g_hero.moby->flags&MOBY_HIDDEN)) {
            copy_matrix3x4(matrix,&g_camera_l00);
            matrix_from_basis_rows(basis,matrix);
            direction.z=1.0f;
            transform_vector(&direction,&direction,basis);
        } else if (g_hero.item_near_wall==1) FastVecScale(&direction,object->rot_rows[1],-1.0f);
        else {
            direction.x=1.0f;
            matrix_mul_vec3(&direction,&direction,g_hero.basis);
        }
        beam->aim_x=fast_arc_tan(direction.x,direction.y);
        value=vec_length_xy(&direction);
        beam->aim_y=fast_arc_tan(value,direction.z);
        vec_copy(matrix, beam);
        target=sheepinator_find_target(object,matrix,&beam->aim_x,&beam->aim_y);
        fast_dec_word_timer(&beam->cooldown);
        if (beam->target) {
            if (beam->target->state==MOBY_FREE) goto clear_target;
            if (beam->target->state==MOBY_DELETED) {
clear_target:
                beam->target=0; beam->cooldown=0;
            }
        }
        if (target || beam->cooldown) {
            if (target) {
                info=moby_get_target_info(target);
                if (target!=beam->target && !beam->cooldown) {
                    beam->target=target;
                    beam->health=IntToFloat(info->max_health);
                    beam->remaining=info->health;
                    beam->cooldown=30;
                    if (beam->health<=1.0f) beam->remaining=0;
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
            beam->remaining-=g_sheepinator_drain_rate_2_l00*(rate*PER_SEC(1));
            if (beam->remaining<0.0f) beam->remaining=0.0f;
            g_sheepinator_gauge_fraction=beam->remaining/beam->health;
        } else g_sheepinator_gauge_fraction=1.0f;
        gauge_popup_show(1,0x60000000,0,g_sheepinator_gauge_fraction);
        if (beam->target && beam->remaining<=0.0f) {
            int target_class=beam->target->oclass;
            if (g_current_map_index==LEVEL_TODANO && target_class==MOBY_CLASS_MUTANT_TEST_SQUIRREL) {
                if (++g_sheepinator_shot_counter>=16 && !g_skill_points[SKILL_POINT_TRY_TO_SLEEP]) {
                    g_skill_points[SKILL_POINT_TRY_TO_SLEEP]=1; snd_play_from_global_bank(1,0,0); msg_box_show_short_text_id_us2(TEXT_YOU_GOT_A_SKILL_POINT,-1); g_scene_trigger_flag_l00=1;
                }
            }
            PlayMobySound(3,0,object);
            dark_sheep_spawn_from_object_us2(beam->target); beam->target=0;
        }
        sheepinator_update_beam_shape(object);
        if (g_sheepinator_light_2_l00==-1) g_sheepinator_light_2_l00=gfx_add_point_light(object->position,7.5f,0.0f,0x207f7f);
        if (g_sheepinator_light_2_l00>=0) {
            g_sheepinator_light_timer_2_l00=20;
            vec_scale_to_length(matrix,object->rot_rows[1],-0.5f);
            FastVecAdd(&matrix[1],beam,matrix);
            { PointLight *light=&g_point_lights_l00[g_sheepinator_light_2_l00];
            float x=matrix[1].x, y=matrix[1].y, z=matrix[1].z; light->position[0]=x; light->position[1]=y; light->position[2]=z; light->radius=7.5f; }
        }
        if (!snd_is_voice_playing_for_owner(object,g_sheepinator_sound_2_l00)) g_sheepinator_sound_2_l00=PlayMobySound(1,4,object);
    } else {
        beam->target=0; beam->active=0; beam->cooldown=0; g_sheepinator_beam_reset_2_l00=1;
        if (g_sheepinator_light_2_l00>=0) {
            vec_scale_to_length(&offset,object->rot_rows[1],-0.5f);
            FastVecAdd(&direction,beam,&offset);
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
