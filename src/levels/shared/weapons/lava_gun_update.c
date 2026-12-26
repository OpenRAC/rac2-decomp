#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/lava_gun.h"

/* The three effect tables are small-data pointers; this unit requires -G8. */
typedef int EffectVectorBits __attribute__((mode(TI)));
typedef struct { char pad[0x70]; float damage; char rest[0x6c]; } EffectClassEntry;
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
extern void anim_start_blended(char *, int, int, int);
extern int coll_process_hit(float, char *, int, char *, int);
extern void FastVecSub(void *, void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void make_hit_descriptor(void *, char *, int, void *, float);
extern void QueueMobyImpact(char *, void *);
extern int StartAttachedEffect(char *, int, char *);
extern s32 hero_l00_set_move_state(int, int);
extern void vec_clear_128(void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void vec_compute_object_to_target(char *, char *, void *, float);
extern void FastVecScale(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void AppendVectorRingEntry(char *, char *, void *, int);
extern void lava_gun_update_blobs(char *);
extern void lava_gun_update_ring_entries(char *);
extern void part_l00_update_effect_slots_2(char *);
extern void ref_L00_00419C98_01(void *, char *);

/* Initializes the effect tables on first update, processes nearby targets while active,
   and advances the emission vector and scrolling phases. */
void lava_l00_gun_update(Moby *moby)
{
    float stream_velocity[4];
    union { EffectVectorBits word; float v[4]; } direction;
    struct { union { EffectVectorBits word; float position[4]; } u; char pad[8]; unsigned char a,b; short id; int pad3c; int flags; } hit;
    int unused, i = 0, hit_count, can_fire;
    LavaGunVars *vars = moby->pvars;
    char **target;
    if (g_hero.items[0].state==HERO_ITEM_RELEASED && g_lava_gun_ring_entries) {
        for (;i<35;i++) { char *p=g_lava_gun_ring_entries+i*64; if (*(int *)(p+0x38)>=0) { table_clear_entry_flag(*(int *)(p+0x38)); *(int *)(p+0x38)=-1; } }
    }
    if (!((unsigned char *)moby)[0x20]) {
        vars->unk_34=AcquireEntitySlot(moby,0,&unused);
        g_lava_gun_beam_slots=level_get_slot_body(moby->oclass,vars->unk_34);
        g_lava_gun_particle_slots=(char *)mem_align_up_sixteen_alt((int)g_lava_gun_beam_slots+0x33e0);
        g_lava_gun_ring_entries=(char *)mem_align_up_sixteen_alt((int)g_lava_gun_particle_slots+0x1f40);
        for (i=124;i>=0;i--) ((EffectParticleSlot *)g_lava_gun_particle_slots)[i].active=1;
        for (i=9;i>=0;i--) ((EffectLargeSlot *)g_lava_gun_beam_slots)[i].active=0;
        { int invalid=-1; for (i=34;i>=0;i--) ((EffectHandleSlot *)g_lava_gun_ring_entries)[i].handle=invalid; }
        vars->unk_3C=0; vars->ring_head=0; vars->unk_40=0; vars->ring_count=0;
        vars->unk_54=0; vars->unk_50=0; vars->unk_58=0; vars->unk_5C=0;
        vars->unk_60=0; vars->unk_64=0; ((unsigned char *)moby)[0x20]=1; vars->handle=-1;
    }
    if (g_hero.items[0].state==HERO_ITEM_RELEASED) {
        { int handle=vars->handle;
        if (handle!=-1 && ((EffectSoundSlot *)((char *)g_sound_state+handle*0x70))->owner==moby && ((EffectSoundSlot *)((char *)g_sound_state+handle*0x70))->active) snd_stop_voice(handle); }
        vars->handle=-1;
        return;
    }
    moby_transform_joint_to_world(moby,0,vars);
    if (((unsigned char *)moby)[0x42]==((unsigned char *)moby)[0x43] && (((unsigned char *)moby)[0x60]&2)) anim_start_blended_with_flags(moby,1,0,2,0);
    can_fire=1;
    if (g_hero.state.current==HERO_STATE_LOOK_WITH_WEAPON) { if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) can_fire=0; }
    else g_hero.weapon_cooldown=40;
    if ((g_pad_state[0x1a0/4]&g_hero.items[0].button_mask) && can_fire && get_ammo(-1) && !g_hero.item_use_locked) {
        math_spring_float_to_goal(&vars->unk_50,&vars->unk_54,10.0f,0.0075f,0.002f,10.0f);
        { int divisor=10; if (vars->unk_60%divisor==0) weapon_spend_ammo(-1,1); }
        ++vars->unk_60;
        if (!snd_is_voice_playing_for_owner(moby,vars->handle)) vars->handle=PlayMobySound(0,4,moby);
        if (((unsigned char *)moby)[0x43]!=2) anim_start_blended(moby,2,0,0);
        hit_count=coll_process_hit(0.5f,vars,16,moby,0);
        if (hit_count>0) { int remaining; target=g_area_hit_targets; remaining=hit_count; do {
            if (*target!=g_hero.moby) {
            FastVecSub(&direction,*target+0x10,moby->position);
            vec_scale_to_length(&direction,&direction,1.0f);
            vec_scale_to_length(&hit,&hit,1.0f);
            make_hit_descriptor(&hit,moby,0x910000,&direction,((EffectClassEntry *)((unsigned int)g_weapon_l00_table+g_item_slot_to_record[29]*0xe0))->damage);
            hit.u.word=direction.word; hit.u.position[3]=5627.925f;
            hit.flags=1; hit.a=9; hit.b=1; hit.id=*(short *)(*target+0xaa);
            QueueMobyImpact(*target,&hit);
            StartAttachedEffect(*target,29,moby); PlayMobySound(1,0,moby);
            }
            target++;
        } while (--remaining); }
    } else {
        { int handle=vars->handle;
        if (handle!=-1 && ((EffectSoundSlot *)((char *)g_sound_state+handle*0x70))->owner==moby && ((EffectSoundSlot *)((char *)g_sound_state+handle*0x70))->active) snd_stop_voice(handle); }
        vars->handle=-1;
        if ((g_pad_state[0x1a4/4]&g_hero.items[0].button_mask) && !get_ammo(-1) && !g_hero.item_use_locked) PlayMobySound(2,0,moby);
        math_spring_float_to_goal(&vars->unk_50,&vars->unk_54,0,0.06f,0.01f,0.125f);
        vars->unk_60=0;
    }
    if (g_hero.state.current==HERO_STATE_LOOK) hero_l00_set_move_state(HERO_STATE_LOOK_WITH_WEAPON,1);
    moby_transform_joint_to_world(moby,0,vars);
    vec_clear_128(stream_velocity); stream_velocity[1]=-1;
    matrix_mul_vec3(stream_velocity,stream_velocity,moby->rot_rows);
    stream_velocity[2]+=0.02f;
    vec_scale_to_length(stream_velocity,stream_velocity,vars->unk_50*0.05f);
    if (g_hero.lock_target) {
        g_hero.unk_BF8=g_hero.lock_target;
        vec_compute_object_to_target(g_hero.lock_target,vars,stream_velocity,vars->unk_50*0.05f);
        if (g_hero_locked_flag) { FastVecScale(&direction,moby->rot_rows[2],0.02f); FastVecAdd(stream_velocity,stream_velocity,&direction); }
        else stream_velocity[2]+=0.02f;
    }
    qcopy(vars->unk_10,vars);
    if (g_hero.state.current) math_apply_axis_rotation_to_quat(stream_velocity,stream_velocity,g_hero.moby->rot_rows[1],-0.09817477f);
    if (vars->unk_50!=0) AppendVectorRingEntry(moby,vars,stream_velocity,40);
    vars->unk_58-=0.1f; if (vars->unk_58<=-8) vars->unk_58+=8;
    vars->unk_5C-=0.025f; if (vars->unk_5C<=-8) vars->unk_5C+=8;
    if (vars->unk_50!=0) { lava_gun_update_blobs(moby); lava_gun_update_ring_entries(moby); }
    else { vars->ring_count=0; vars->unk_3C=0; vars->ring_head=0; vars->unk_40=0; }
    part_l00_update_effect_slots_2(moby);
    if (g_game_l00_mode!=2 && ((unsigned char *)moby)[0x31]) ref_L00_00419C98_01(ref_L00_00419C98_00,moby);
}
