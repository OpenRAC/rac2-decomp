/* lava_l00_gun_update_l00_pal, the PAL copy of lava_gun_update_l00: the same C, where rename anim_start_blended becomes anim_start_blended_pal; rename StartAttachedEffect becomes StartAttachedEffect_pal; rename hero_set_move_state_l00 becomes hero_set_move_state_l00_pal; rename lava_gun_update_blobs becomes lava_gun_update_blobs_pal; rename part_update_effect_slots_2_l00 becomes part_update_effect_slots_2_l00_pal; lit 10.0f becomes 12.0f. */
#include "common.h"
#include "enums/game_mode.h"
#include "structs/voice.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "structs/pad.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/render.h"
#include "game/animation.h"
#include "game/camera.h"
#include "game/hero.h"
#include "game/moby.h"
#include "pvars/damosel_lava_gun.h"

/* The private data of the object, as far as this file uses it. */

typedef struct { char pad[0x30]; int active; char rest[12]; } EffectParticleSlot;
typedef struct { char pad[0x514]; int active; char rest[24]; } EffectLargeSlot;
typedef struct { char pad[0x38]; int handle; int rest; } EffectHandleSlot;
extern char *g_lava_gun_particle_slots __attribute__((sda));
extern char *g_lava_gun_ring_entries __attribute__((sda));
extern char *g_lava_gun_beam_slots __attribute__((sda));
extern Moby *g_nearby_mobys_l00[];
extern int g_spherical_world_l00;
extern int g_current_game_mode_l00;
extern char lava_gun_draw_shot[];
extern void anim_start_blended_pal(char *, int, int, int);
extern int coll_process_hit(float, char *, int, char *, int);
extern int StartAttachedEffect_pal(char *, int, char *);
extern s32 hero_set_move_state_l00_pal(int, int);
extern void lava_gun_update_blobs_pal(char *);
extern void part_update_effect_slots_2_l00_pal(char *);

/* Initializes the effect tables on first update, processes nearby targets while active,
   and advances the emission vector and scrolling phases. */
void lava_l00_gun_update_l00_pal(Moby *object)
{
    float vector[4];
    union { VecQuad word; float v[4]; } direction;
    struct { union { VecQuad word; float position[4]; } u; char pad[8]; unsigned char a,b; short id; int pad3c; int flags; } packet;
    int unused, i = 0, count, enabled;
    DamoselLavaGunVars *state = object->pvars;
    char **target;
    if (g_hero.items[0].state==HERO_ITEM_RELEASED && g_lava_gun_ring_entries) {
        for (;i<35;i++) { char *entry=g_lava_gun_ring_entries+i*64; if (*(int *)(entry+0x38)>=0) { effect_slot_free(*(int *)(entry+0x38)); *(int *)(entry+0x38)=-1; } }
    }
    if (!((unsigned char *)object)[0x20]) {
        state->handle_2=AcquireEntitySlot(object,0,&unused);
        g_lava_gun_beam_slots=level_get_slot_body(object->oclass,state->handle_2);
        g_lava_gun_particle_slots=(char *)mem_align_up_sixteen_alt((int)g_lava_gun_beam_slots+0x33e0);
        g_lava_gun_ring_entries=(char *)mem_align_up_sixteen_alt((int)g_lava_gun_particle_slots+0x1f40);
        for (i=124;i>=0;i--) ((EffectParticleSlot *)g_lava_gun_particle_slots)[i].active=1;
        for (i=9;i>=0;i--) ((EffectLargeSlot *)g_lava_gun_beam_slots)[i].active=0;
        { int invalid=-1; for (i=34;i>=0;i--) ((EffectHandleSlot *)g_lava_gun_ring_entries)[i].handle=invalid; }
        state->ring_tail=0; state->ring_head=0; state->ring_frames=0; state->ring_count=0;
        state->stream_accel=0; state->stream_speed=0; state->scroll=0; state->scroll_2=0;
        state->fire_frames=0; state->is_firing=0; ((unsigned char *)object)[0x20]=1; state->handle=-1;
    }
    if (g_hero.items[0].state==HERO_ITEM_RELEASED) {
        { int handle=state->handle;
        if (handle!=-1 && (char *)g_sound_state.voices[handle].moby==object && g_sound_state.voices[handle].state) snd_stop_voice(handle); }
        state->handle=-1;
        return;
    }
    moby_transform_joint_to_world(object,0,state);
    if (((unsigned char *)object)[0x42]==((unsigned char *)object)[0x43] && (((unsigned char *)object)[0x60]&2)) anim_start_blended_with_flags(object,1,0,2,0);
    enabled=1;
    if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON) { if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) enabled=0; }
    else g_hero.weapon_cooldown=33;
    if ((g_pad_state.held& g_hero.items[0].button_mask) && enabled && get_ammo(-1) && !g_hero.item_use_locked) {
        math_spring_float_to_goal(&state->stream_speed,&state->stream_accel,10.0f,0.009000001f,0.0024f,12.0f);
        { int divisor=10; if (state->fire_frames%divisor==0) weapon_spend_ammo(-1,1); }
        ++state->fire_frames;
        if (!snd_is_voice_playing_for_owner(object,state->handle)) state->handle=PlayMobySound(0,4,object);
        if (((unsigned char *)object)[0x43]!=2) anim_start_blended_pal(object,2,0,0);
        count=coll_process_hit(0.5f,state,16,object,0);
        if (count>0) { int remaining; target=g_nearby_mobys_l00; remaining=count; do {
            if (*target!=g_hero.moby) {
            FastVecSub(&direction,*target+0x10,object->position);
            vec_scale_to_length(&direction,&direction,1.0f);
            vec_scale_to_length(&packet,&packet,1.0f);
            make_hit_descriptor(&packet,object,0x910000,&direction,(&g_weapon_table_l00[g_item_slot_to_record[ITEM_LAVA_GUN]])->damage);
            packet.u.word=direction.word; packet.u.position[3]=HIT_PUSH_MARK;
            packet.flags=1; packet.a=9; packet.b=1; packet.id=*(short *)(*target+0xaa);
            QueueMobyImpact(*target,&packet);
            StartAttachedEffect_pal(*target,29,object); PlayMobySound(1,0,object);
            }
            target++;
        } while (--remaining); }
    } else {
        { int handle=state->handle;
        if (handle!=-1 && (char *)g_sound_state.voices[handle].moby==object && g_sound_state.voices[handle].state) snd_stop_voice(handle); }
        state->handle=-1;
        if ((g_pad_state.pressed& g_hero.items[0].button_mask) && !get_ammo(-1) && !g_hero.item_use_locked) PlayMobySound(2,0,object);
        math_spring_float_to_goal(&state->stream_speed,&state->stream_accel,0,0.072000004f,0.012f,0.15f);
        state->fire_frames=0;
    }
    if (g_hero.state.current==HERO_STATE_LOOK) hero_set_move_state_l00_pal(HERO_STATE_LOOK_WITH_WEAPON,1);
    moby_transform_joint_to_world(object,0,state);
    vec_clear_128(vector); vector[1]=-1;
    matrix_mul_vec3(vector,vector,object->rot_rows);
    vector[2]+=0.02f;
    vec_scale_to_length(vector,vector,state->stream_speed*0.05f);
    if (g_hero.lock_target) {
        g_hero.aim_target=g_hero.lock_target;
        vec_compute_object_to_target(g_hero.lock_target,state,vector,state->stream_speed*0.05f);
        if (g_spherical_world_l00) { FastVecScale(&direction,object->rot_rows[2],0.02f); FastVecAdd(vector,vector,&direction); }
        else vector[2]+=0.02f;
    }
    qcopy(state->nozzle,state);
    if (g_hero.state.current) math_apply_axis_rotation_to_quat(vector,vector,g_hero.moby->rot_rows[1],-0.09817477f);
    if (state->stream_speed!=0) AppendVectorRingEntry(object,state,vector,33);
    state->scroll-=0.1f; if (state->scroll<=-8) state->scroll+=8;
    state->scroll_2-=0.025f; if (state->scroll_2<=-8) state->scroll_2+=8;
    if (state->stream_speed!=0) { lava_gun_update_blobs_pal(object); lava_gun_update_ring_entries(object); }
    else { state->ring_count=0; state->ring_tail=0; state->ring_head=0; state->ring_frames=0; }
    part_update_effect_slots_2_l00_pal(object);
    if (g_current_game_mode_l00!=GAME_MODE_CUTSCENE && ((unsigned char *)object)[0x31]) gfx_register_overlay_draw_callback(lava_gun_draw_shot,object);
}
