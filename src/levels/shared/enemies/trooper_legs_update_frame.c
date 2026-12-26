#include "common.h"
#include "structs/moby.h"
#include "pvars/trooper.h"
typedef struct __attribute__((packed)) { u64 fields[6]; } AnimationParameters;
typedef struct { char prefix[0x38]; u8 *owner; char suffix[4]; } TargetSlot;
extern TargetSlot g_target_slot_table[];
extern char g_camera_l09_position[];
extern int g_current_map_index MACRO_ADDR;
extern u8 *g_moby_record_table __attribute__((sda));
extern int g_release_busy_flag __attribute__((sda));
extern float fast_vec_dist(void *,void *);
extern int moby_apply_damage_to_object(void *,void *,int),part_spawn_damage_debris(void *,void *,void *);
extern int math_random_int_below(int),weapon_select_aim_target(void *,int,void *,int,float,float);
extern int moby_is_hero_or_special(void *);
extern void trooper_legs_init(void *),enemy_apply_stored_values_helper(void *);
extern void TransferStateToNearestEligibleObject(void *),part_spawn_small_burst(void *,float),moby_destroy_linked(void *);
extern void trooper_compute_aim_target(void *),shared_counter_release(void *);
extern void moby_update_ground_check(void *),anim_start_blended(void *,int,int,int),moby_set_state(void *,int,int);
extern void FastVecScale(void *,void *,float),SetDeathBits(void *,int,int),DeleteMoby(void *);

/* Mirrors the parent's measured 48-byte animation parameter block into its child,
 * releases detached effects and propagates the live target slot.
 */
/* Main per-frame step for the enemy: runs its animation, passes the state on to the torso and removes everything when it dies. */
void trooper_legs_update_frame(Moby *object)
{
    TrooperVars *state = object->pvars;
    TrooperTorsoVars *vars;
    TrooperTorsoVars *moved;
    u8 **effects;
    int before, result, i, remove = 0;
    if (object->behavior == TROOPER_STARTS) trooper_legs_init(object);
    if (object->in_view && fast_vec_dist(object->position, g_camera_l09_position) < 24.0f) {
        moby_update_ground_check(object); object->shadow_range = 22;
    }
    if (object->hit_slot == MOBY_NO_HIT) {
        Moby *child = state->torso;
        if (child && child->oclass == MOBY_CLASS_MEGACORP_TROOPER_TORSO && child->state != MOBY_FREE && child->state != MOBY_DELETED) {
            if (child->hit_slot != MOBY_NO_HIT) {
                int index = child->hit_slot;
                TargetSlot *slots = g_target_slot_table;
                if (slots[index].owner == child) {
                    object->hit_slot = index;
                    slots[object->hit_slot].owner = object;
                }
            }
        }
    }
    before = object->state;
    result = moby_apply_damage_to_object(object, &state->reaction, 0);
    if (g_current_map_index == 9 && state->reaction.attacker_slot != -1) {
        if (!moby_is_hero_or_special(g_moby_record_table + (state->reaction.attacker_slot << 8))) g_release_busy_flag = 0;
        state->reaction.attacker_slot = -1;
    }
    if (result) {
        Moby *child;
        enemy_apply_stored_values_helper(object);
        child = state->torso;
        if (child) {
            if (result == 4) {
                object->flags &= ~MOBY_IS_TARGET;
                state->torso->flags &= 0xEFFF;
                state->torso->parts_left |= 0x300;
                state->info.health = 0;
                moved = state->torso->pvars;
                *(AnimationParameters *)&moved->info = *(AnimationParameters *)&state->info;
                part_spawn_damage_debris(state->torso, &moved->parts, &moved->info);
                TransferStateToNearestEligibleObject(object);
                part_spawn_small_burst(object,0.4f);
                moby_destroy_linked(object);
                if (before >= 4 && !math_random_int_below(2) && !state->ride_state &&
                    state->path != -1 && state->path == state->entry_path) {
                    if (object->next_seq != 17) anim_start_blended(object,17,0,5);
                    state->reaction.land_anim_time = (float)state->reaction.big_land_time;
                    state->reaction.top_anim_time = (float)state->reaction.big_top_time;
                    state->reaction.area_path = -1;
                    FastVecScale(state->reaction.velocity,state->reaction.velocity,0.05f);
                } else qzero(state->reaction.velocity);
                {
                    int j;
                    effects = (u8 **)state->arms;
                for (j = 0; j < 2; j++) {
                    if (effects[j]) {
                        *(u16 *)((effects[j]) + 0x34) &= 0xFFFD;
                        *(u16 *)((effects[j]) + 0x34) &= 0xFFFE;
                        effects[j][0x31] = 1;
                        effects[j] = 0;
                    }
                } }
            } else {
                vars = child->pvars;
                *(AnimationParameters *)&vars->info = *(AnimationParameters *)&state->info;
                part_spawn_damage_debris(state->torso,&vars->parts,&vars->info);
                anim_start_blended(state->torso,object->next_seq,0,3);
                state->torso->anim_speed = object->anim_speed;
                if (!(state->torso->parts_left & 0x80)) {
                    state->is_blind = 1;
                    if (object->behavior != TROOPER_IS_HIT) moby_set_state(object,TROOPER_SHOOTS_WILDLY,TROOPER_IS_BLIND);
                }
                { u8 *target = state->torso; if (!(*(u16 *)(target + 0x7C) & 0x10)) *(u16 *)(target + 0x7C) |= 0x100; }
                { u8 *target = state->torso; if (!(*(u16 *)(target + 0x7C) & 0x20)) *(u16 *)(target + 0x7C) |= 0x200; }
                effects = (u8 **)state->arms;
                for (i = 0; i < 2; i++) {
                    if (effects[i] && !((state->torso->parts_left >> (i+4)) & 1)) {
                        *(u16 *)((effects[i]) + 0x34) &= 0xFFFD;
                        effects[i] = 0;
                    }
                }
            }
        }
    }
    weapon_select_aim_target(object,state->area,0,0,0.0f,0.0f);
    trooper_compute_aim_target(object);
    if (state->info.morph == 2) remove = 1;
    else {
        Moby *child = state->torso;
        if (child && child->oclass == MOBY_CLASS_MEGACORP_TROOPER_TORSO && child->state != MOBY_FREE && child->state != MOBY_DELETED)
            remove = ((u8 *)child->pvars)[0x2E] == 2;
    }
    if (remove) {
        shared_counter_release(object); moby_destroy_linked(object); TransferStateToNearestEligibleObject(object);
        SetDeathBits(object,0,3); DeleteMoby(object);
    }
}
