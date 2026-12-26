/* func_PAL_L03_00431370, the PAL copy of func_L00_00419C98: the same C, where rename func_002A7470 becomes func_PAL_002A7E68; rename func_0032D758 becomes func_PAL_0032F0B8; rename-macro func_L12_002C8BD0 becomes func_PAL_L12_002C8C58; rename func_L00_0041A5C0 becomes func_PAL_L00_0041F868; rename func_L00_0041BAE8 becomes func_PAL_L00_00420D90; lit 10.0f becomes 12.0f; rename func_L00_002C42E0 becomes func_PAL_L12_002C8C58. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct LavaL03L00GunUpdateVars {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10[4];
    /* 0x20 */ u8 pad_20[0x14];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ s32 handle;
    /* 0x3C */ s32 unk_3C;
    /* 0x40 */ s32 unk_40;
    /* 0x44 */ s32 unk_44;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 pad_4C[0x4];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ s32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ s32 unk_60;
    /* 0x64 */ s32 unk_64;
} LavaL03L00GunUpdateVars;

/* The three effect tables are small-data pointers; this unit requires -G8. */
typedef int EffectVectorBits __attribute__((mode(TI)));
typedef struct { char pad[0x70]; float value; char rest[0x6c]; } EffectClassEntry;
typedef struct { char pad[0x74]; unsigned char active; char gap[0x13]; char *owner; } EffectSoundSlot;
typedef struct { char pad[0x30]; int active; char rest[12]; } EffectParticleSlot;
typedef struct { char pad[0x514]; int active; char rest[24]; } EffectLargeSlot;
typedef struct { char pad[0x38]; int handle; int rest; } EffectHandleSlot;
extern int g_pad_state[];
extern unsigned char g_item_slot_to_record[];
extern EffectClassEntry g_weapon_l00_table[];
extern EffectSoundSlot g_sound_state[];
extern char *g_lava_gun_particle_slots __attribute__((sda));
extern char *g_lava_gun_ring_entries __attribute__((sda));
extern char *g_lava_gun_beam_slots __attribute__((sda));
extern char *g_area_hit_targets[];
extern int g_hero_locked_flag;
extern int g_game_l00_mode;
extern char ref_L00_00419C98_00[];
extern void table_clear_entry_flag(int);
extern int AcquireEntitySlot(char *, int, int *);
extern char *level_get_slot_body(int, int);
extern unsigned char *mem_align_up_sixteen_alt(int);
extern void snd_stop_voice(int);
extern void anim_start_blended_with_flags(char *, int, int, int, int);
extern int fast_dec_word_timer(int *);
extern int get_ammo(int);
extern float math_spring_float_to_goal(float *, float *, float, float, float, float);
extern int weapon_spend_ammo(int, int);
extern int snd_is_voice_playing_for_owner(char *, int);
extern int PlayMobySound(int, int, char *);
extern void anim_start_blended_pal(char *, int, int, int);
extern int coll_process_hit(float, char *, int, char *, int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void make_hit_descriptor(void *, char *, int, void *, float);
extern void QueueMobyImpact(char *, void *);
extern int StartAttachedEffect_pal(char *, int, char *);
extern s32 hero_l12_set_move_state_pal(int, int);
extern void vec_clear_128(void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_compute_object_to_target(char *, char *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void AppendVectorRingEntry(char *, char *, void *, int);
extern void lava_gun_update_blobs_pal(char *);
extern void lava_gun_update_ring_entries(char *);
extern void part_l00_update_effect_slots_2_pal(char *);
extern void ref_L00_00419C98_01(void *, char *);

/* Initializes the effect tables on first update, processes nearby targets while active,
   and advances the emission vector and scrolling phases. */
void lava_l03_l00_gun_update_pal(Moby *moby)
{
    float forward[4];
    union { EffectVectorBits word; float v[4]; } direction;
    struct { union { EffectVectorBits word; float position[4]; } u; char pad[8]; unsigned char a,b; short id; int pad3c; int flags; } packet;
    int unused, i = 0, count, enabled;
    LavaL03L00GunUpdateVars *state = moby->pvars;
    char **target;
    if (g_hero.items[0].state==HERO_ITEM_RELEASED && g_lava_gun_ring_entries) {
        for (;i<35;i++) { char *ring_entry=g_lava_gun_ring_entries+i*64; if (*(int *)(ring_entry+0x38)>=0) { table_clear_entry_flag(*(int *)(ring_entry+0x38)); *(int *)(ring_entry+0x38)=-1; } }
    }
    if (!((unsigned char *)moby)[0x20]) {
        state->unk_34=AcquireEntitySlot(moby,0,&unused);
        g_lava_gun_beam_slots=level_get_slot_body(moby->oclass,state->unk_34);
        g_lava_gun_particle_slots=(char *)mem_align_up_sixteen_alt((int)g_lava_gun_beam_slots+0x33e0);
        g_lava_gun_ring_entries=(char *)mem_align_up_sixteen_alt((int)g_lava_gun_particle_slots+0x1f40);
        for (i=124;i>=0;i--) ((EffectParticleSlot *)g_lava_gun_particle_slots)[i].active=1;
        for (i=9;i>=0;i--) ((EffectLargeSlot *)g_lava_gun_beam_slots)[i].active=0;
        { int invalid=-1; for (i=34;i>=0;i--) ((EffectHandleSlot *)g_lava_gun_ring_entries)[i].handle=invalid; }
        state->unk_3C=0; state->unk_48=0; state->unk_40=0; state->unk_44=0;
        state->unk_54=0; state->unk_50=0; state->unk_58=0; state->unk_5C=0;
        state->unk_60=0; state->unk_64=0; ((unsigned char *)moby)[0x20]=1; state->handle=-1;
    }
    if (g_hero.items[0].state==HERO_ITEM_RELEASED) {
        { int handle=state->handle;
        if (handle!=-1 && ((EffectSoundSlot *)((char *)g_sound_state+handle*0x70))->owner==moby && ((EffectSoundSlot *)((char *)g_sound_state+handle*0x70))->active) snd_stop_voice(handle); }
        state->handle=-1;
        return;
    }
    moby_transform_joint_to_world(moby,0,state);
    if (((unsigned char *)moby)[0x42]==((unsigned char *)moby)[0x43] && (((unsigned char *)moby)[0x60]&2)) anim_start_blended_with_flags(moby,1,0,2,0);
    enabled=1;
    if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON) { if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) enabled=0; }
    else g_hero.weapon_cooldown=33;
    if ((g_pad_state[0x1a0/4]& g_hero.items[0].button_mask) && enabled && get_ammo(-1) && !g_hero.item_use_locked) {
        math_spring_float_to_goal(&state->unk_50,&state->unk_54,10.0f,0.009000001f,0.0024f,12.0f);
        { int divisor=10; if (state->unk_60%divisor==0) weapon_spend_ammo(-1,1); }
        ++state->unk_60;
        if (!snd_is_voice_playing_for_owner(moby,state->handle)) state->handle=PlayMobySound(0,4,moby);
        if (((unsigned char *)moby)[0x43]!=2) anim_start_blended_pal(moby,2,0,0);
        count=coll_process_hit(0.5f,state,16,moby,0);
        if (count>0) { int remaining; target=g_area_hit_targets; remaining=count; do {
            if (*target!=g_hero.moby) {
            FastVecSub(&direction,*target+0x10,moby->position);
            vec_scale_to_length(&direction,&direction,1.0f);
            vec_scale_to_length(&packet,&packet,1.0f);
            make_hit_descriptor(&packet,moby,0x910000,&direction,((EffectClassEntry *)((unsigned int)g_weapon_l00_table+g_item_slot_to_record[29]*0xe0))->value);
            packet.u.word=direction.word; packet.u.position[3]=5627.925f;
            packet.flags=1; packet.a=9; packet.b=1; packet.id=*(short *)(*target+0xaa);
            QueueMobyImpact(*target,&packet);
            StartAttachedEffect_pal(*target,29,moby); PlayMobySound(1,0,moby);
            }
            target++;
        } while (--remaining); }
    } else {
        { int handle=state->handle;
        if (handle!=-1 && ((EffectSoundSlot *)((char *)g_sound_state+handle*0x70))->owner==moby && ((EffectSoundSlot *)((char *)g_sound_state+handle*0x70))->active) snd_stop_voice(handle); }
        state->handle=-1;
        if ((g_pad_state[0x1a4/4]& g_hero.items[0].button_mask) && !get_ammo(-1) && !g_hero.item_use_locked) PlayMobySound(2,0,moby);
        math_spring_float_to_goal(&state->unk_50,&state->unk_54,0,0.072000004f,0.012f,0.15f);
        state->unk_60=0;
    }
    if (g_hero.state.current==HERO_STATE_LOOK) hero_l12_set_move_state_pal(HERO_STATE_LOOK_WITH_WEAPON,1);
    moby_transform_joint_to_world(moby,0,state);
    vec_clear_128(forward); forward[1]=-1;
    matrix_mul_vec3(forward,forward,moby->rot_rows);
    forward[2]+=0.02f;
    vec_scale_to_length(forward,forward,state->unk_50*0.05f);
    if (g_hero.lock_target) {
        g_hero.unk_BF8=g_hero.lock_target;
        vec_compute_object_to_target(g_hero.lock_target,state,forward,state->unk_50*0.05f);
        if (g_hero_locked_flag) { FastVecScale(&direction,moby->rot_rows[2],0.02f); FastVecAdd(forward,forward,&direction); }
        else forward[2]+=0.02f;
    }
    qcopy(state->unk_10,state);
    if (g_hero.state.current) math_apply_axis_rotation_to_quat(forward,forward,g_hero.moby->rot_rows[1],-0.09817477f);
    if (state->unk_50!=0) AppendVectorRingEntry(moby,state,forward,33);
    state->unk_58-=0.1f; if (state->unk_58<=-8) state->unk_58+=8;
    state->unk_5C-=0.025f; if (state->unk_5C<=-8) state->unk_5C+=8;
    if (state->unk_50!=0) { lava_gun_update_blobs_pal(moby); lava_gun_update_ring_entries(moby); }
    else { state->unk_44=0; state->unk_3C=0; state->unk_48=0; state->unk_40=0; }
    part_l00_update_effect_slots_2_pal(moby);
    if (g_game_l00_mode!=2 && ((unsigned char *)moby)[0x31]) ref_L00_00419C98_01(ref_L00_00419C98_00,moby);
}
