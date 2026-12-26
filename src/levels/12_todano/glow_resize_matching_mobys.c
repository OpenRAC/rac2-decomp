#include "common.h"
#include "pvars/guard.h"
#include "pvars/space_tourist.h"
#include "pvars/spinning_effect_todano.h"
#include "pvars/mutant_squirrel.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

extern void moby_update_eased_node(void *,void *,int,float,float);
extern void moby_copy_color(u8 *,u8 *);
extern f32 math_approach_target_with_direction_mode(void *,void *,int,float,float,float,float);
extern void guard_spray_flame_sprites(u8 *);
extern void FastVecSub(void *,void *,void *);
extern float vec_length_xy(void *);
extern float fast_arc_tan(float,float);
extern float fast_subtract_rotations(float,float);
extern float math_random_float_range(float,float);

typedef struct TodanoPartnerBlock { float x[12]; } TodanoPartnerBlock;
typedef struct TodanoPartnerSlot { u8 pad[0x38]; u8 *object; u32 tail; } TodanoPartnerSlot;
extern TodanoPartnerSlot g_contact_l12_push_table[];
extern u8 g_hero_prev_position[];
extern void InitStateDataWithPartner(u8 *);
extern void enemy_apply_stored_values_helper(u8 *);
extern void path_hand_state_to_nearest(u8 *);
extern void moby_destroy_linked(u8 *);
extern void guard_update_aim_point(u8 *);
extern int moby_apply_damage_to_object(u8 *, void *, int);
extern int part_spawn_damage_debris(u8 *, void *, void *);
extern void SpawnExplosionEffects(void *, void *, void *, float, float, int, int, int, float, float, float, float, int, float, int, int, int, int, int);
extern int math_random_int_below(int);
extern void anim_start_blended(void *, s32, s32, s32);
extern void FastVecScale(void *, void *, float);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(u8 *);
extern int weapon_select_aim_target(u8 *, int, int, int, float, float);

extern u8 g_hero_l12_state_records[];

extern s32 func_315148();

extern void func_31E1D0();

extern s32 func_32D988();

extern s32 func_2F15C8(void *arg0);

extern void func_2F0A60(void *buf, s32 arg1, u32 arg2, s32 arg3, f32 x, f32 y, f32 z);

extern void func_322AF8(void *arg0, void *arg1);

extern void func_326948(void *arg0, void *arg1, s32 arg2, f32 x, f32 y);

extern s32 func_3205F8(void *arg0, s32 arg1, s32 arg2);

extern s32 func_364DF8(s32 arg0, s32 arg1, void *arg2);

extern void func_314008(void *arg0);

extern f32 func_2F2950(f32 x, f32 y);

extern s32 g_moby_list_start __attribute__((sda));

extern s32 D_L12_001B2E9C_2;

extern u16 *g_moby_l12_group_lists[];

extern s32 g_current_map_index __attribute__((sda));

extern s32 GetFirstMobyInGroup(u8 **out, s32 kind, s32 arg2, s32 arg3);

extern s32 GetNextMobyInGroup(u8 **out, u32 value, s32 arg2, s32 arg3);

extern void gfx_l00_draw_billboard_quad(void *arg0, s32 arg1, f32 arg2, f32 arg3);

typedef struct UpdateVars {
    u8 pad[0x100];
    float direction[4];
    int pad110;
    int timer114;
    int timer118;
    int timer11C;
    u8 *partner;
} UpdateVars;
/* An offset from a small symbol is retail's tied lui/load and lui $at/store, kept out of delay
   slots: these globals are read and written as elements, not as bare symbols. */
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 g_unlocked_item_flags MACRO_ADDR;
extern u32 g_object_state_flags_f, g_pad_held_flags;
extern int g_partner_mode_words[] __attribute__((sda));
extern int g_glow_resize_flags[] __attribute__((sda));
extern u8 g_requirement_queue[];
extern void moby_reset_matching_effects(u8 *);
extern void func_002A0F48(u8 *);
extern void moby_set_state(void *, s32, s32);
extern void moby_reset_vars_defaults(u8 *);
extern int hero_is_reachable_for_count(u8 *, int, float);
extern void level_apply_index_for_key(u8 *);
extern int req_push_queue(void *, int);
extern s32 req_launch_queued(void *);
extern char *GetLocalizedString(int);
extern int level_l00_call_module_handler_with_arg_9(void *,int);
extern void text_print_localized_formatted(int,int);
extern int game_is_either_mode_two(void);
extern void DeleteMoby(u8 *);
extern void moby_set_byte_on_group(int,int);
extern void help_unlock_entry(int);
extern void value_set_entry_by_index(int,int);
extern int MemcardSave(int,int);
extern int fast_dec_word_timer(int *);
extern int FloatToInt(float);
extern float vec_distance_xy(void *,void *);
extern float FastDiffRots(float,float);
extern float FastVecLength(void *);
extern float FastAddRotations(float,float);
extern void vec_build_spherical_offset(void *,float,float,float);
extern void FastVecAdd(void *,void *,void *);
extern void moby_copy_joint_transform_to_object(u8 *,u8 *,int,int);

/* func_L12_003A0F00 is defined in L12_00398E50-mirror.c. */

/* func_L12_003A6F48 is defined in L12_00398E50-color-g8.c. */

/* Scales the tracked object's field by the level's own rate, for every match. */
void glow_resize_matching_mobys(Moby *object) {
    s32 mode = g_current_map_index;
    f32 scale = 1.2f;
    u8 *out;

    if (mode == 0 || mode == 0x12) {
        scale = 1.0f;
    }
    GetFirstMobyInGroup(&out, object->group, 0, 0);
    while (out != 0) {
        Moby *cur = out;

        if (cur->in_view != 0) {
            u32 *cur_vars = cur->pvars;

            if (cur->oclass == object->oclass) {
                f32 ratio = object->scale / *(f32 *)((u32)((u8 *)object->pclass) + 0x24);

                gfx_l00_draw_billboard_quad(cur->position, cur_vars[1], scale * ratio, 0.5f);
            }
        }
        GetNextMobyInGroup(&out, (u32)out, 0, 0);
    }
}

/* Inlined, so its 0.3f is a constant loaded at each call rather than a pseudo shared across
   the first call. */
static __inline__ void TurnJoint(void *self, void *joint, int index, float rate) {
    moby_update_eased_node(self,joint,index,rate,0.3f);
}

/* Updates the item trade NPC (moby class 2001). It spawns a partner object, talks to the hero,
   and keeps turning its head to follow the hero or look around. */
void UpdateTodanoItemTradeNpc(Moby *self) {
    UpdateVars *vars = self->pvars;
    float target[4] __attribute__((aligned(16)));
    float position[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float pitch, turn;
    float rate;
    int active;
    Moby *partner;
    moby_reset_matching_effects(self);
    switch (self->state) {
    case 0:
        if (!g_item_owned_flags[ITEM_ARMOR_MAGNETIZER]) {
            partner = CreateMoby(0x127B /* moby class 4731 */);
            vars->partner = partner;
            if (partner) {
                partner->draw_dist = (u16)self->draw_dist;
                vars->partner[0x30] = self->update_dist;
                *(u64 *)(vars->partner+0x38) = self->light;
                *(u32 *)(vars->partner+0x78) = self->glow_color;
                vars->partner[0x31] = 1;
                func_002A0F48(vars->partner);
                if (g_object_state_flags_f & 0x200000) moby_set_state(self,2,-1);
                else moby_set_state(self,1,-1);
            }
            moby_reset_vars_defaults(self);
        } else {
            DeleteMoby(self);
            return;
        }
        break;
    case 1:
        if (hero_is_reachable_for_count(self,10,2.5f)) {
            level_apply_index_for_key(self);
            if (req_push_queue(g_requirement_queue,0x75)) {
                req_launch_queued(g_requirement_queue);
                moby_set_state(self,2,-1);
            }
        }
        break;
    case 2:
        g_glow_resize_flags[1] = 1;
        if (g_partner_mode_words[1] == 2) {
            self->in_view = 0;
            {
                u16 flags = self->flags | 1;
                int partnerMode = g_partner_mode_words[1];
                self->flags = flags;
                if (partnerMode == 2) {
                    *(u16 *)(vars->partner+0x34) |= 1;
                    vars->partner[0x31] = 0;
                }
            }
        }
        if (!game_is_either_mode_two()) {
            g_glow_resize_flags[1] = 0;
            self->in_view = 1;
            self->flags &= ~1;
            *(u16 *)(vars->partner+0x34) &= ~1;
            vars->partner[0x31] = 1;
            if (g_item_owned_flags[ITEM_QWARK_STATUETTE]) moby_set_state(self,4,-1);
            else moby_set_state(self,3,-1);
        }
        break;
    case 3:
        if (g_item_owned_flags[ITEM_QWARK_STATUETTE]) moby_set_state(self,4,-1);
        else if (hero_is_reachable_for_count(self,10,2.5f)) {
            level_l00_call_module_handler_with_arg_9(GetLocalizedString(0x27D3),2);
            level_apply_index_for_key(self);
        }
        break;
    case 4:
        if (!g_item_owned_flags[ITEM_QWARK_STATUETTE]) moby_set_state(self,3,-1);
        else if (hero_is_reachable_for_count(self,10,2.5f)) {
            text_print_localized_formatted(0x27D4,-1);
            level_apply_index_for_key(self);
            if ((g_pad_held_flags & 0x10) && req_push_queue(g_requirement_queue,0x76)) {
                req_launch_queued(g_requirement_queue);
                moby_set_state(self,5,-1);
            }
        }
        break;
    case 5:
        g_glow_resize_flags[1] = 1;
        if (g_partner_mode_words[1] == 2) {
            self->in_view = 0;
            {
                u16 flags = self->flags | 1;
                int partnerMode = g_partner_mode_words[1];
                self->flags = flags;
                if (partnerMode == 2) {
                    *(u16 *)(vars->partner+0x34) |= 1;
                    vars->partner[0x31] = 0;
                }
            }
        }
        if (!game_is_either_mode_two()) {
            g_glow_resize_flags[1] = 0;
            self->in_view = 1;
            self->flags &= ~1;
            DeleteMoby(vars->partner);
            vars->partner = 0;
            if (self->group != 0xFF) moby_set_byte_on_group(self->group,1);
            if (!g_item_owned_flags[ITEM_ARMOR_MAGNETIZER]) {
                g_item_owned_flags[ITEM_QWARK_STATUETTE] = 0;
                g_item_owned_flags[0x69] = 0;
                help_unlock_entry(7);
                value_set_entry_by_index(0x1245,-1);
                MemcardSave(0,-1);
                DeleteMoby(self);
                return;
            }
        }
        break;
    }
    if (self->state != 0) {
        if (self->next_seq < 2 && fast_dec_word_timer(&vars->timer11C)) {
            vars->timer11C = FloatToInt(math_random_float_range(1200.0f,2400.0f));
            if (self->next_seq != 2) anim_start_blended(self,2,0,10);
        }
        else if ((self->anim_flags & 2) && self->next_seq == math_random_int_below(2))
            anim_start_blended(self,math_random_int_below(2)==0,0,10);
    }
    rate = 0.02f;
    active = 0;
    if (self->next_seq == 0 || self->next_seq == 2) {
        active = 1;
        if (vec_distance_xy(self->position,g_hero.motion.pos) < 8.0f &&
            FastDiffRots(self->rot[2],fast_arc_tan(g_hero.motion.body_center[0]-self->position[0],g_hero.motion.body_center[1]-self->position[1])) < 1.5707964897155762f) {
                if (FastVecLength(g_hero.motion.displacement) > 0.01f) vars->timer114 = 120;
                else fast_dec_word_timer(&vars->timer114);
        } else if (vars->timer114) {
            vars->timer114 = 0;
            qcopy(vars->direction,g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&vars->timer118)) {
            float randomTurn;
            vars->timer118 = FloatToInt(math_random_float_range(180.0f,300.0f));
            randomTurn = FastAddRotations(self->rot[2],math_random_float_range(-90.0f,90.0f)*0.01745329424738884f);
            pitch = math_random_float_range(0.0f,30.0f)*0.01745329424738884f;
            vec_build_spherical_offset(vars->direction,6.0f,randomTurn,pitch);
            FastVecAdd(vars->direction,vars->direction,self->position);
        }
        if (vars->timer114) {
            qcopy(target,g_hero.motion.body_center);
            rate = 0.04f;
        } else qcopy(target,vars->direction);
    }
    if (active) {
        qcopy(position,self->position);
        position[2] += 2.0f;
        FastVecSub(delta,target,position);
        turn = fast_subtract_rotations(fast_arc_tan(delta[0],delta[1]),self->rot[2]);
        pitch = -fast_arc_tan(vec_length_xy(delta),delta[2]);
        if (turn > 1.5707964897155762f) turn = 1.5707964897155762f;
        else if (turn < -1.5707964897155762f) turn = -1.5707964897155762f;
        if (pitch > 0.523598849773407f) pitch = 0.523598849773407f;
        else if (pitch < -0.523598849773407f) pitch = -0.523598849773407f;
        *(float *)((u8 *)vars+0x64) = pitch;
        *(float *)((u8 *)vars+0x68) = turn*0.6f;
        *(float *)((u8 *)vars+0xE8) = turn*0.4f;
    }
    if (g_unlocked_item_flags) *(float *)((u8 *)vars+0x70) = 2.75f;
    TurnJoint(self,vars,0,rate);
    TurnJoint(self,(u8 *)vars+0x80,1,rate);
    if (vars->partner) moby_copy_joint_transform_to_object(self,vars->partner,2,0);
}

/* func_L12_003BE7D0 is defined in L12_003BE7D0-g8.c. */

/* func_L12_003D4110 is defined in L12_00398E50-spring-g8.c. */

/* func_L12_003DE4B0 is defined in L12_00398E50-g8.c (this unit has no $gp access for it). */

/* func_L12_003DF9A0 is defined in L12_00398E50-waypoint-g8.c. */

/* func_L12_003E04B8 is defined in L12_003E04B8-g8.c. */

/* func_L12_003E0858 is defined in L12_00398E50-launch-qcopy.c. */

/* func_L12_003E0BF0 is defined in L12_003E0BF0-g16.c. */

/* func_L12_003E1638 is defined in L12_00398E50-g8.c. */

/* Raises the measured flag on every record of the object's own table. */
/* Alerts every Mutant Test-Squirrel in the same group as this object. */
void squirrel_alert_group(Moby *object) {
    s32 moby_base;
    s16 *entry;
    s16 *table;

    if (object->group == 0xFF)
        return;
    table = g_moby_l12_group_lists[object->group];
    if (table == 0)
        return;
    entry = table;
    moby_base = g_moby_list_start;
    do {
        u32 offset = (*(u16 *)entry & 0x7FFF) << 8;

        if (*(s8 *)(moby_base + offset + 0x20) >= 0) {
            if (*(s16 *)(moby_base + offset + 0xAA) == MOBY_CLASS_MUTANT_TEST_SQUIRREL)
                *(u16 *)(*(u32 *)(moby_base + offset + 0x68) + 0x366) = 1;
        }
    } while (*entry++ >= 0);
}

extern s32 *g_path_zone_table[];
extern s32 point_in_path_xy(void *, void *, s32);
extern void anim_start_blended(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* Finds the Mutant Test-Squirrel in a group whose zone contains the given object, wakes it up
   and makes it go for that object. */
u8 *squirrel_alert_for_object(s32 index, u8 *obj)
{
    u16 *list = g_moby_l12_group_lists[index];
    u16 *entry;
    u8 *found = 0;

    if (list == 0) {
        return 0;
    }
    entry = list;
    do {
        Moby *rec = (u8 *)g_moby_list_start + (*entry & 0x7FFF) * 0x100;

        if (rec->oclass == MOBY_CLASS_MUTANT_TEST_SQUIRREL) {
            u8 *vars = rec->pvars;
            s32 *zone = g_path_zone_table[*(s32 *)(vars + 0x138)];

            if (point_in_path_xy(obj + 0x10, zone + 4, zone[0]) != 0) {
                if (rec->state == 9) {
                    rec->flags = (rec->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
                    rec->collision = rec->pclass->collision;
                    if (rec->next_seq != 5) {
                        anim_start_blended(rec, 5, 0, 10);
                    }
                    moby_set_state(rec, 10, -1);
                } else if (rec != 0 && rec->state != MOBY_FREE && rec->state != MOBY_DELETED) {
                    moby_set_state(rec, 11, 4);
                    if (rec->next_seq != 7) {
                        anim_start_blended(rec, 7, 0, 0x14);
                    }
                }
                *(u8 **)(vars + 0x374) = obj;
                found = rec;
                break;
            }
        }
    } while ((s16)*entry++ >= 0);
    return found;
}

/* func_L12_003EB470 is defined in L12_00398E50-g8.c. */

/* func_L12_00402B48 is defined in L12_00402B48-g16.c. */

/* func_L12_00402DF8 is defined in L12_00402DF8-g8.c. */

/* func_L12_00404778 is defined in L12_00398E50-g8.c (it reads a pointer through $gp). */

/* func_L12_00412548 is defined in L12_00398E50-collision.c. */

/* func_L12_00412898 is defined in L12_00412898-g8.c. */

/* func_L12_00412E50 is defined in L12_00412E50-g8.c. */

/* func_L12_00413108 is defined in L12_00413108-por.c. */

/* func_L12_004135A8 is defined in L12_00398E50-init-g8.c. */

/* Handles the guard being hurt. When it is hit or dies, it hands its helper objects over to
   its partner object and resets itself. */
void guard_handle_hit_handover(Moby *moby) {
    GuardVars *vars = moby->pvars;
    int old_state, hit_result;
    if (!moby->behavior) InitStateDataWithPartner(moby);
    if (moby->hit_slot == MOBY_NO_HIT) {
        Moby *partner=*(void **)&vars->head_turn.manip.quat[2];
        if (partner && partner->oclass==0x114B /* moby class 4427 */ && partner->state!=254 && partner->state!=253) {
            int index;
            if (partner->hit_slot!=255) {
                TodanoPartnerSlot *slots=g_contact_l12_push_table;
                index=partner->hit_slot;
                if (slots[index].object==partner) {
                    moby->hit_slot=index;
                    slots[moby->hit_slot].object=moby;
                }
            }
        }
    }
    old_state=moby->state;
    hit_result=moby_apply_damage_to_object(moby,&vars->move.radius,0);
    if (hit_result) {
        enemy_apply_stored_values_helper(moby);
        if (*(void **)&vars->head_turn.manip.quat[2]) {
            if (hit_result==4) {
                u8 *p; int i; int alive;
                moby->flags&=~MOBY_IS_TARGET;
                *(u16 *)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0x34)&=0xEFFF;
                *(u16 *)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0x7C)|=0x300;
                vars->info.health=0;
                p=*(u8 **)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0x68);
                *(TodanoPartnerBlock *)(p+0x20)=*(TodanoPartnerBlock *)&vars->info.health;
                part_spawn_damage_debris(*(void **)&vars->head_turn.manip.quat[2],p+0x50,p+0x20);
                path_hand_state_to_nearest(moby);
                SpawnExplosionEffects(*(void **)&vars->head_turn.manip.quat[2],&vars->move.blocked_frames,0,0,0,4,0,0,2,1,9,1,-1,0,0,0,-1,0,0x810001);
                moby_destroy_linked(moby);
                if (old_state>=4 && !math_random_int_below(2)) {
                    if (moby->next_seq!=17) anim_start_blended(moby,17,0,5);
                    vars->move.wall_point[0]=*(s8 *)((u8 *)vars + 0xBF);
                    vars->move.ground_normal[1]=*(s8 *)((u8 *)vars + 0xBE);
                    *(s32 *)&vars->move.last_step[3]=-1;
                    FastVecScale(&vars->move.blocked_frames,&vars->move.blocked_frames,0.05f);
                } else qzero(&vars->move.blocked_frames);
                alive=1;
                p=((u8 *)vars->head_turn.manip.quat);
                for(i=1;i>=0;i--,p+=4) {
                    if (*(u8 **)p) {
                        *(u16 *)(*(u8 **)p+0x34)&=0xFFFD;
                        *(u16 *)(*(u8 **)p+0x34)&=0xFFFE;
                        (*(u8 **)p)[0x31]=alive;
                        *(u8 **)p=0;
                    }
                }
            } else {
                u8 *p; Moby *other; int i;
                p=*(u8 **)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0x68);
                *(TodanoPartnerBlock *)(p+0x20)=*(TodanoPartnerBlock *)&vars->info.health;
                part_spawn_damage_debris(*(void **)&vars->head_turn.manip.quat[2],p+0x50,p+0x20);
                anim_start_blended(*(void **)&vars->head_turn.manip.quat[2],moby->next_seq,0,3);
                *(float *)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0x48)=moby->anim_speed;
                if (!(*(u16 *)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0x7C)&0x80)) {
                    *(u8 *)((u8 *)vars + 0x30F)=1;
                    if(moby->behavior!=9) func_31E1D0(moby,13,8);
                }
                { Moby *partner=*(void **)&vars->head_turn.manip.quat[2];
                if(!(partner->parts_left&0x10)) partner->parts_left|=0x100; }
                { Moby *partner=*(void **)&vars->head_turn.manip.quat[2];
                if(!(partner->parts_left&0x20)) partner->parts_left|=0x200; }
                for(i=0;i<2;i++) {
                    p=((u8 *)vars->head_turn.manip.quat)+i*4;
                    other=*(u8 **)p;
                    if(other && !((*(u16 *)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0x7C)>>(i+4))&1)) {
                        other->flags&=~MOBY_NO_UPDATE;
                        *(u8 **)p=0;
                    }
                }
            }
        }
    }
    if(moby->in_view && fast_vec_dist(moby->position,g_hero_prev_position)<24.0f) {
        moby_update_ground_check(moby); moby->shadow_range=22;
    }
    weapon_select_aim_target(moby,vars->charges,0,0,0,0);
    guard_update_aim_point(moby);
}

/* Aims the guard's partner object and its two hand objects at the target, and shakes them
   randomly when the guard is stunned. */
void guard_aim_partner_hands(Moby *moby) {
    GuardVars *vars=moby->pvars; float offset[4]; int i;
    u8 *p=*(void **)&vars->head_turn.manip.quat[2];
    if(p && *(short *)(p+0xAA)==0x114B /* moby class 4427 */ && p[0x20]!=254 && p[0x20]!=253) {
        moby_copy_color(moby,p);
        moby_transform_joint_to_world(moby,0,((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0x10);
        math_approach_target_with_direction_mode(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0xF8,&vars->head_turn.manip.quat[3],0,vars->head_turn.manip.blend,*(f32 *)&vars->move.path,*(f32 *)&vars->move.path_point,vars->move.target_distance);
        *(float *)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0x48)=moby->anim_speed;
        if(moby->state>=1 && moby->state<=3) guard_spray_flame_sprites(moby);
        if(vars->aim.found==1 && !*(u8 *)((u8 *)vars + 0x30F)) {
            moby_transform_joint_to_world(*(void **)&vars->head_turn.manip.quat[2],4,offset);
            FastVecSub(offset,vars->aim.position,offset);
            *(f32 *)&vars->patrol_area=fast_subtract_rotations(-fast_arc_tan(vec_length_xy(offset),offset[2]),*(float *)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0xF4));
            *(f32 *)&vars->target_in_patrol_area=fast_subtract_rotations(fast_arc_tan(offset[0],offset[1]),*(float *)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0xF8));
        }
        moby_update_eased_node(*(void **)&vars->head_turn.manip.quat[2],vars->unk_210,3,0.02f,0.3f);
        if(!*(u8 *)((u8 *)vars + 0x30F) && (((u8 *)*(void **)&vars->head_turn.manip.quat[2]))[0x42]>=8 && (((u8 *)*(void **)&vars->head_turn.manip.quat[2]))[0x42]<11) {
                for(i=0;i<2;i++) {
                    u8 *joint_vars=(u8 *)vars+i*0x80;
                    if((*(u16 *)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0x7C)>>(i+4))&1) {
                        moby_transform_joint_to_world(*(void **)&vars->head_turn.manip.quat[2],i,offset);
                        FastVecSub(offset,vars->aim.position,offset);
                        *(float *)(joint_vars+0x384)=-fast_arc_tan(vec_length_xy(offset),offset[2]);
                        *(float *)(joint_vars+0x388)=fast_subtract_rotations(fast_arc_tan(offset[0],offset[1]),*(float *)(((u8 *)*(void **)&vars->head_turn.manip.quat[2])+0xF8));
                        if(i) { if(*(float *)(joint_vars+0x388)>0.087266475f) *(float *)(joint_vars+0x388)=0.087266475f; }
                        else { if(*(f32 *)((u8 *)vars + 0x388)<-0.087266475f) *(f32 *)((u8 *)vars + 0x388)=-0.087266475f; }
                    }
                }
        } else if(*(u8 *)((u8 *)vars + 0x30F)) {
            u8 *joint_vars=vars;
            for(i=1;i>=0;i--,joint_vars+=0x80) {
                *(float *)(joint_vars+0x384)=math_random_float_range(-1.57079637f,1.57079637f)*0.5f;
                *(float *)(joint_vars+0x388)=math_random_float_range(-1.57079637f,1.57079637f)*0.5f;
            }
        }
        for(i=0;i<2;i++) moby_update_eased_node(*(void **)&vars->head_turn.manip.quat[2],((u8 *)vars->head_turn.rot)+i*0x80,i+7,0.02f,0.3f);
    }
}

/* Clears the measured state word and, for the tracked object, the mirror. */
void guard_clear_hit_value(Moby *object) {
    GuardVars *state = object->pvars;
    Moby *tracked;

    object->collision = 0;
    tracked = *(void **)&state->head_turn.manip.quat[2];
    if (tracked != 0) {
        if (tracked->oclass == 0x114B /* moby class 4427 */) {
            if (tracked->state != MOBY_FREE) {
                if (tracked->state != MOBY_DELETED)
                    tracked->collision = 0;
            }
        }
    }
}

/* Copies the tracked object's timer into the state word, for both objects. */
void guard_restore_hit_value(Moby *object) {
    if (object != 0) {
        if (object->state != 0xFE) {
            if (object->state != 0xFD) {
                Moby *tracked;
                object->collision = object->pclass->collision;
                tracked = *(u8 **)&((GuardVars *)object->pvars)->head_turn.manip.quat[2];
                if (tracked != 0) {
                    if (tracked->oclass == 0x114B /* moby class 4427 */) {
                        if (tracked->state != MOBY_FREE) {
                            if (tracked->state != MOBY_DELETED)
                                tracked->collision = tracked->pclass->collision;
                        }
                    }
                }
            }
        }
    }
}

/* Registers the measured two-slot primitive on the given object. */
void gfx_add_two_glow_sprites(u8 *object) {
    s32 buffer[4];

    func_315148(object, 2, buffer);
    func_2F0A60(buffer, 0x2E, 0x8080FFFF, 1, 0.25f, 0.0f, 0.0f);
    func_2F0A60(buffer, 0xC, 0x8020F020, 1, 0.25f, 0.0f, 0.0f);
}

/* Advances the measured state machine of the given object. */
void rising_object_update(Moby *object) {
    switch (object->state) {
    case 0:
        if (func_32D988(object) != 0)
            func_31E1D0(object, 1, -1);
        break;
    case 1:
        if (object->position[2] < 160.0f)
            object->position[2] = object->position[2] + 0.0833333358f;
        break;
    }
}

/* Re-arms the measured two-slot primitive after the counter step. */
void joint_pair_advance_counter(Moby *object) {
    SpaceTouristVars *state = object->pvars;
    u16 counter;

    func_322AF8(object, (u8 *)state + 0x50);
    func_326948(object, (u8 *)state + 0x6C0, 1, 0.03f, 0.3f);
    func_326948(object, (u8 *)state + 0x640, 0, 0.03f, 0.3f);
    counter = object->state_time;
    if (counter <= 0xFFFE)
        object->state_time = counter + 1;
}

/* Resets the measured slot state and re-arms the primitive. */
void joint_slots_reset_advance(Moby *object) {
    MutantSquirrelVars *state = object->pvars;
    u16 counter;

    func_322AF8(object, (u8 *)state + 0x50);
    func_2F15C8(&state->unk_360);
    func_2F15C8(&state->unk_362);
    counter = object->state_time;
    if (counter <= 0xFFFE)
        object->state_time = counter + 1;
    func_326948(object, (u8 *)state + 0x240, 1, 0.03f, 0.3f);
    func_326948(object, (u8 *)state + 0x2C0, 0, 0.03f, 0.3f);
}

/* Opens the measured window and starts the sub-object. */
void spinning_effect_update_todano(Moby *object) {
    SpinningEffectTodanoVars *state = object->pvars;
    u8 *record;
    s32 index;

    if (object->state == 0) {
        object->state = 1;
        object->update_dist = 0x20;
        object->draw_dist = 0x20;
        state->unk_00 = -1;
    }
    object->rot[2] = func_2F2950(object->rot[2], 0.017453294f);
    index = state->unk_00;
    record = g_hero_l12_state_records + index * 0x70;
    if (*(u8 **)(record + 0x88) != object || *(u8 *)(record + 0x74) == 0)
        state->unk_00 = func_364DF8(0, 4, object);
    if (func_3205F8(object, 0x10000, 0) != 0)
        func_314008(object);
}
