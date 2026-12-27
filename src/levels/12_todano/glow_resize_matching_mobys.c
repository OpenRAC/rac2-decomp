#include "common.h"
#include "enums/text_id.h"
#include "structs/path.h"
#include "globals/request_queue.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/pad.h"
#include "pvars/trooper.h"
#include "pvars/space_tourist.h"
#include "pvars/spinning_effect_todano.h"
#include "pvars/mutant_squirrel.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/animation.h"
#include "game/audio.h"
#include "game/hero.h"
#include "game/particles.h"
#include "game/render.h"
#include "game/save.h"
#include "game/ui.h"
#include "structs/impact.h"
#include "structs/voice.h"
#include "pvars/todano_item_trade_npc.h"

extern f32 math_approach_target_with_direction_mode(void *, float, void *, float, float, float, int);
extern void guard_spray_flame_sprites_l12(u8 *);

typedef struct TodanoPartnerBlock { float x[12]; } TodanoPartnerBlock;
extern Impact g_impact_queue_l12[];
extern CameraSystem g_camera_l12;
extern void InitStateDataWithPartner(u8 *);
extern void enemy_apply_stored_values_helper(u8 *);
extern void path_hand_state_to_nearest(u8 *);
extern void guard_update_aim_point(u8 *);
extern int weapon_select_aim_target(u8 *, int, float, float, int, int);

extern Moby *g_moby_pool_start_l12 __attribute__((sda));

extern u16 *g_moby_group_lists_l12[];

extern s32 g_current_map_index __attribute__((sda));

/* An offset from a small symbol is retail's tied lui/load and lui $at/store, kept out of delay
   slots: these globals are read and written as elements, not as bare symbols. */
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u8 g_cheats MACRO_ADDR;
extern u32 g_object_state_flags_f;
extern int g_partner_mode_words[] __attribute__((sda));
extern int g_weapon_wheel_slot_seven_l12[] __attribute__((sda));
extern RequestQueue g_request_queue_l12;
extern char *GetLocalizedString(int);
extern void text_print_localized_formatted(int,int);

/* Scales the tracked object's field by the level's own rate, for every match. */
void glow_resize_matching_mobys(Moby *object) {
    s32 mode = g_current_map_index;
    f32 scale = 1.2f;
    u8 *out;

    if (mode == LEVEL_ARANOS_TUTORIAL || mode == LEVEL_DAMOSEL) {
        scale = 1.0f;
    }
    GetFirstMobyInGroup(&out, object->group, 0, 0);
    while (out != 0) {
        Moby *cur = out;

        if (cur->in_view != 0) {
            u32 *cur_vars = cur->pvars;

            if (cur->oclass == object->oclass) {
                f32 ratio = object->scale / object->pclass->scale;

                gfx_draw_billboard_quad_l00(cur->position, cur_vars[1], scale * ratio, 0.5f);
            }
        }
        GetNextMobyInGroup(&out, out, 0, 0);
    }
}

/* Inlined, so its 0.3f is a constant loaded at each call rather than a pseudo shared across
   the first call. */
static __inline__ void TurnJoint(void *self, void *joint, int index, float rate) {
    joint_turn_update(self,joint,index,rate,0.3f);
}

/* Updates the item trade NPC (moby class 2001). It spawns a partner object, talks to the hero,
   and keeps turning its head to follow the hero or look around. */
void UpdateTodanoItemTradeNpc(Moby *self) {
    TodanoItemTradeNpcVars *vars = self->pvars;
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
            partner = CreateMoby(MOBY_CLASS_ARMOR_MAGNETIZER_SHOWN);
            vars->partner = partner;
            if (partner) {
                partner->draw_dist = (u16)self->draw_dist;
                vars->partner[0x30] = self->update_dist;
                ((Moby *)vars->partner)->light = self->light;
                ((Moby *)vars->partner)->glow_color = self->glow_color;
                vars->partner[0x31] = 1;
                refresh_moby_spatial_bounds(vars->partner);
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
            if (req_push_queue(&g_request_queue_l12,0x75)) {
                req_launch_queued(&g_request_queue_l12);
                moby_set_state(self,2,-1);
            }
        }
        break;
    case 2:
        g_weapon_wheel_slot_seven_l12[1] = 1;
        if (g_partner_mode_words[1] == 2) {
            self->in_view = 0;
            {
                u16 flags = self->flags | 1;
                int partnerMode = g_partner_mode_words[1];
                self->flags = flags;
                if (partnerMode == 2) {
                    ((Moby *)vars->partner)->flags |= MOBY_HIDDEN;
                    vars->partner[0x31] = 0;
                }
            }
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l12[1] = 0;
            self->in_view = 1;
            self->flags &= ~MOBY_HIDDEN;
            ((Moby *)vars->partner)->flags &= ~MOBY_HIDDEN;
            vars->partner[0x31] = 1;
            if (g_item_owned_flags[ITEM_QWARK_STATUETTE]) moby_set_state(self,4,-1);
            else moby_set_state(self,3,-1);
        }
        break;
    case 3:
        if (g_item_owned_flags[ITEM_QWARK_STATUETTE]) moby_set_state(self,4,-1);
        else if (hero_is_reachable_for_count(self,10,2.5f)) {
            ui_show_help_short_l00(GetLocalizedString(TEXT_YOU_NEED_THE_QWARK_FIGURE),2);
            level_apply_index_for_key(self);
        }
        break;
    case 4:
        if (!g_item_owned_flags[ITEM_QWARK_STATUETTE]) moby_set_state(self,3,-1);
        else if (hero_is_reachable_for_count(self,10,2.5f)) {
            text_print_localized_formatted(TEXT_TRADE_QWARK_FIGURE_FOR_ARMOR_MAGNETIZER,-1);
            level_apply_index_for_key(self);
            if ((g_pad_state.pressed & PAD_TRIANGLE) && req_push_queue(&g_request_queue_l12,0x76)) {
                req_launch_queued(&g_request_queue_l12);
                moby_set_state(self,5,-1);
            }
        }
        break;
    case 5:
        g_weapon_wheel_slot_seven_l12[1] = 1;
        if (g_partner_mode_words[1] == 2) {
            self->in_view = 0;
            {
                u16 flags = self->flags | 1;
                int partnerMode = g_partner_mode_words[1];
                self->flags = flags;
                if (partnerMode == 2) {
                    ((Moby *)vars->partner)->flags |= MOBY_HIDDEN;
                    vars->partner[0x31] = 0;
                }
            }
        }
        if (!game_is_either_mode_two()) {
            g_weapon_wheel_slot_seven_l12[1] = 0;
            self->in_view = 1;
            self->flags &= ~MOBY_HIDDEN;
            DeleteMoby(vars->partner);
            vars->partner = 0;
            if (self->group != 0xFF) moby_set_group_command(self->group,1);
            if (!g_item_owned_flags[ITEM_ARMOR_MAGNETIZER]) {
                g_item_owned_flags[ITEM_QWARK_STATUETTE] = 0;
                g_item_owned_flags[0x69] = 0;
                give_item(ITEM_ARMOR_MAGNETIZER);
                msg_box_show_short_text_id(TEXT_YOU_GOT_THE_ARMOR_MAGNETIZER,-1);
                MemcardSave(0,-1);
                DeleteMoby(self);
                return;
            }
        }
        break;
    }
    if (self->state != 0) {
        if (self->next_seq < 2 && fast_dec_word_timer(&vars->timer11_c)) {
            vars->timer11_c = FloatToInt(math_random_float_range(1200.0f,2400.0f));
            if (self->next_seq != 2) anim_start_blended(self,2,0,10);
        }
        else if ((self->anim_flags & MOBY_ANIM_ENDED) && self->next_seq == math_random_int_below(2))
            anim_start_blended(self,math_random_int_below(2)==0,0,10);
    }
    rate = 0.02f;
    active = 0;
    if (self->next_seq == 0 || self->next_seq == 2) {
        active = 1;
        if (vec_distance_xy(self->position,g_hero.motion.pos) < 8.0f &&
            FastDiffRots(self->rot[2],fast_arc_tan(g_hero.motion.body_center[0]-self->position[0],g_hero.motion.body_center[1]-self->position[1])) < DEG(90)) {
                if (FastVecLength(g_hero.motion.displacement) > 0.01f) vars->timer114 = 120;
                else fast_dec_word_timer(&vars->timer114);
        } else if (vars->timer114) {
            vars->timer114 = 0;
            qcopy(vars->direction,g_hero.motion.body_center);
        }
        if (fast_dec_word_timer(&vars->timer118)) {
            float randomTurn;
            vars->timer118 = FloatToInt(math_random_float_range(180.0f,300.0f));
            randomTurn = FastAddRotations(self->rot[2],math_random_float_range(-90.0f,90.0f)*DEG(1));
            pitch = math_random_float_range(0.0f,30.0f)*DEG(1);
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
        if (turn > DEG(90)) turn = DEG(90);
        else if (turn < -DEG(90)) turn = -DEG(90);
        if (pitch > DEG(30)) pitch = DEG(30);
        else if (pitch < -DEG(30)) pitch = -DEG(30);
        *(float *)((u8 *)vars+0x64) = pitch;
        *(float *)((u8 *)vars+0x68) = turn*0.6f;
        *(float *)((u8 *)vars+0xE8) = turn*0.4f;
    }
    if (g_cheats) *(float *)((u8 *)vars+0x70) = 2.75f;
    TurnJoint(self,vars,0,rate);
    TurnJoint(self,(u8 *)vars+0x80,1,rate);
    if (vars->partner) moby_copy_joint_transform_to_object(self,vars->partner,2,0);
}

/* Alerts every Mutant Test-Squirrel in the same group as this object. */
void squirrel_alert_group(Moby *object) {
    s32 moby_base;
    s16 *entry;
    s16 *table;

    if (object->group == 0xFF)
        return;
    table = g_moby_group_lists_l12[object->group];
    if (table == 0)
        return;
    entry = table;
    moby_base = g_moby_pool_start_l12;
    do {
        u32 offset = (*(u16 *)entry & 0x7FFF) << 8;

        if (*(s8 *)(moby_base + offset + 0x20) >= 0) {
            if (*(s16 *)(moby_base + offset + 0xAA) == MOBY_CLASS_MUTANT_TEST_SQUIRREL)
                *(u16 *)(*(u32 *)(moby_base + offset + 0x68) + 0x366) = 1;
        }
    } while (*entry++ >= 0);
}

extern LevelPath *g_paths_l12[];

typedef struct {
    /* 0x000 */ u8 pad_000[0x138];
    /* 0x138 */ s32 path_index;
    /* 0x13C */ u8 pad_13C[0x238];
    /* 0x374 */ u8 *unk_374;
} SquirrelAlertForObjectVars;

/* Finds the Mutant Test-Squirrel in a group whose zone contains the given object, wakes it up
   and makes it go for that object. */
u8 *squirrel_alert_for_object(s32 index, Moby *obj)
{
    u16 *list = g_moby_group_lists_l12[index];
    u16 *entry;
    Moby *found = 0;

    if (list == 0) {
        return 0;
    }
    entry = list;
    do {
        Moby *rec = &g_moby_pool_start_l12[*entry & 0x7FFF];

        if (rec->oclass == MOBY_CLASS_MUTANT_TEST_SQUIRREL) {
            SquirrelAlertForObjectVars *vars = rec->pvars;
            LevelPath *zone = g_paths_l12[vars->path_index];

            if (point_in_path_xy(obj->position, zone->points, zone->count) != 0) {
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
                vars->unk_374 = obj;
                found = rec;
                break;
            }
        }
    } while ((s16)*entry++ >= 0);
    return (unsigned char *)found;
}

/* Handles the guard being hurt. When it is hit or dies, it hands its helper objects over to
   its partner object and resets itself. */
void guard_handle_hit_handover(Moby *moby) {
    TrooperVars *vars = moby->pvars;
    int old_state, hit_result;
    if (!moby->behavior) InitStateDataWithPartner(moby);
    if (moby->hit_slot == MOBY_NO_HIT) {
        Moby *partner=vars->torso;
        if (partner && partner->oclass==MOBY_CLASS_TROOPER_TORSO && partner->state!=MOBY_FREE && partner->state!=MOBY_DELETED) {
            int index;
            if (partner->hit_slot!=255) {
                Impact *slots=g_impact_queue_l12;
                index=partner->hit_slot;
                if (slots[index].target==partner) {
                    moby->hit_slot=index;
                    slots[moby->hit_slot].target=moby;
                }
            }
        }
    }
    old_state=moby->state;
    hit_result=moby_apply_damage_to_object(moby,&vars->reaction.fade.timer,0);
    if (hit_result) {
        enemy_apply_stored_values_helper(moby);
        if (vars->torso) {
            if (hit_result==4) {
                u8 *p; int i; int alive;
                moby->flags&=~MOBY_IS_TARGET;
                vars->torso->flags&=0xEFFF;
                vars->torso->parts_left|=0x300;
                vars->info.health=0;
                p=vars->torso->pvars;
                *(TodanoPartnerBlock *)(p+0x20)=*(TodanoPartnerBlock *)&vars->info.health;
                part_spawn_damage_debris(vars->torso,p+0x50,p+0x20);
                path_hand_state_to_nearest(moby);
                SpawnExplosionEffects(vars->torso,vars->reaction.velocity,0,0,0,4,0,0,2,1,9,1,-1,0,0,0,-1,0,0x810001);
                moby_destroy_linked(moby);
                if (old_state>=4 && !math_random_int_below(2)) {
                    if (moby->next_seq!=17) anim_start_blended(moby,17,0,5);
                    vars->reaction.land_anim_time=vars->reaction.big_land_time;
                    vars->reaction.top_anim_time=vars->reaction.big_top_time;
                    vars->reaction.area_path=-1;
                    FastVecScale(vars->reaction.velocity,vars->reaction.velocity,0.05f);
                } else qzero(vars->reaction.velocity);
                alive=1;
                p=((u8 *)vars->arms);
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
                p=vars->torso->pvars;
                *(TodanoPartnerBlock *)(p+0x20)=*(TodanoPartnerBlock *)&vars->info.health;
                part_spawn_damage_debris(vars->torso,p+0x50,p+0x20);
                anim_start_blended(vars->torso,moby->next_seq,0,3);
                vars->torso->anim_speed=moby->anim_speed;
                if (!(vars->torso->parts_left&0x80)) {
                    vars->is_blind=1;
                    if(moby->behavior!=TROOPER_IS_HIT) moby_set_state(moby,TROOPER_SHOOTS_WILDLY,TROOPER_IS_BLIND);
                }
                { Moby *partner=vars->torso;
                if(!(partner->parts_left&0x10)) partner->parts_left|=0x100; }
                { Moby *partner=vars->torso;
                if(!(partner->parts_left&0x20)) partner->parts_left|=0x200; }
                for(i=0;i<2;i++) {
                    p=((u8 *)vars->arms)+i*4;
                    other=*(u8 **)p;
                    if(other && !((vars->torso->parts_left>>(i+4))&1)) {
                        other->flags&=~MOBY_NO_UPDATE;
                        *(u8 **)p=0;
                    }
                }
            }
        }
    }
    if(moby->in_view && fast_vec_dist(moby->position,g_camera_l12.pos)<24.0f) {
        moby_update_ground_check(moby); moby->shadow_range=22;
    }
    weapon_select_aim_target(moby, vars->area, 0, 0, 0, 0);
    guard_update_aim_point(moby);
}

typedef struct {
    /* 0x000 */ u8 pad_000[0x384];
    /* 0x384 */ f32 unk_384;
    /* 0x388 */ f32 unk_388;
} GuardAimPartnerHandsJointVars;

/* Aims the guard's partner object and its two hand objects at the target, and shakes them
   randomly when the guard is stunned. */
void guard_aim_partner_hands(Moby *moby) {
    TrooperVars *vars=moby->pvars; float offset[4]; int i;
    Moby *p=vars->torso;
    if(p && p->oclass==MOBY_CLASS_TROOPER_TORSO && p->state!=254 && p->state!=253) {
        moby_copy_color(moby,p);
        moby_transform_joint_to_world(moby,0,vars->torso->position);
        math_approach_target_with_direction_mode(((u8 *)vars->torso)+0xF8, vars->torso_yaw, &vars->torso_turn_velocity, vars->move.turn_accel, vars->move.turn_braking, vars->move.max_turn_speed, 0);
        vars->torso->anim_speed=moby->anim_speed;
        if(moby->state>=1 && moby->state<=TROOPER_FOLLOWS_PATH) guard_spray_flame_sprites_l12(moby);
        if(vars->aim.found==1 && !vars->is_blind) {
            moby_transform_joint_to_world(vars->torso,4,offset);
            FastVecSub(offset,vars->aim.position,offset);
            vars->torso_turn.goal[1]=fast_subtract_rotations(-fast_arc_tan(vec_length_xy(offset),offset[2]),vars->torso->rot[1]);
            vars->torso_turn.goal[2]=fast_subtract_rotations(fast_arc_tan(offset[0],offset[1]),vars->torso->rot[2]);
        }
        joint_turn_update(vars->torso,&vars->torso_turn,3,0.02f,0.3f);
        if(!vars->is_blind && vars->torso->seq>=8 && vars->torso->seq<11) {
                for(i=0;i<2;i++) {
                    u8 *joint_vars=(u8 *)vars+i*0x80;
                    if((vars->torso->parts_left>>(i+4))&1) {
                        moby_transform_joint_to_world(vars->torso,i,offset);
                        FastVecSub(offset,vars->aim.position,offset);
                        ((GuardAimPartnerHandsJointVars *)joint_vars)->unk_384=-fast_arc_tan(vec_length_xy(offset),offset[2]);
                        ((GuardAimPartnerHandsJointVars *)joint_vars)->unk_388=fast_subtract_rotations(fast_arc_tan(offset[0],offset[1]),vars->torso->rot[2]);
                        if(i) { if(((GuardAimPartnerHandsJointVars *)joint_vars)->unk_388>DEG(5)) ((GuardAimPartnerHandsJointVars *)joint_vars)->unk_388=DEG(5); }
                        else { if(vars->arm_turns[0].goal[2]<-DEG(5)) vars->arm_turns[0].goal[2]=-DEG(5); }
                    }
                }
        } else if(vars->is_blind) {
            u8 *joint_vars=vars;
            for(i=1;i>=0;i--,joint_vars+=0x80) {
                ((GuardAimPartnerHandsJointVars *)joint_vars)->unk_384=math_random_float_range(-1.5707964f,1.5707964f)*0.5f;
                ((GuardAimPartnerHandsJointVars *)joint_vars)->unk_388=math_random_float_range(-1.5707964f,1.5707964f)*0.5f;
            }
        }
        for(i=0;i<2;i++) joint_turn_update(vars->torso,((u8 *)vars->arm_turns)+i*0x80,i+7,0.02f,0.3f);
    }
}

/* Clears the measured state word and, for the tracked object, the mirror. */
void guard_clear_hit_value(Moby *object) {
    TrooperVars *state = object->pvars;
    Moby *tracked;

    object->collision = 0;
    tracked = state->torso;
    if (tracked != 0) {
        if (tracked->oclass == MOBY_CLASS_TROOPER_TORSO) {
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
        if (object->state != MOBY_FREE) {
            if (object->state != MOBY_DELETED) {
                Moby *tracked;
                object->collision = object->pclass->collision;
                tracked = *(u8 **)&((TrooperVars *)object->pvars)->torso;
                if (tracked != 0) {
                    if (tracked->oclass == MOBY_CLASS_TROOPER_TORSO) {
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

    moby_transform_joint_to_world(object, 2, buffer);
    gfx_draw_billboard_quad(buffer, 0x2E, 0x8080FFFF, 1, 0.25f, 0.0f, 0.0f);
    gfx_draw_billboard_quad(buffer, 0xC, 0x8020F020, 1, 0.25f, 0.0f, 0.0f);
}

/* Advances the measured state machine of the given object. */
void rising_object_update(Moby *object) {
    switch (object->state) {
    case 0:
        if (moby_is_switched_on(object) != 0)
            moby_set_state(object, 1, -1);
        break;
    case 1:
        if (object->position[2] < 160.0f)
            object->position[2] = object->position[2] + PER_SEC(5);
        break;
    }
}

/* Re-arms the measured two-slot primitive after the counter step. */
void joint_pair_advance_counter(Moby *object) {
    SpaceTouristVars *state = object->pvars;
    u16 counter;

    gfx_update_color_fade(object, &state->fade);
    joint_turn_update(object, &state->joint1_turn, 1, 0.03f, 0.3f);
    joint_turn_update(object, &state->joint0_turn, 0, 0.03f, 0.3f);
    counter = object->state_time;
    if (counter <= 0xFFFE)
        object->state_time = counter + 1;
}

/* Resets the measured slot state and re-arms the primitive. */
void joint_slots_reset_advance(Moby *object) {
    MutantSquirrelVars *state = object->pvars;
    u16 counter;

    gfx_update_color_fade(object, &state->fade);
    FastDecTimer(&state->call_delay);
    FastDecTimer(&state->idle_frames);
    counter = object->state_time;
    if (counter <= 0xFFFE)
        object->state_time = counter + 1;
    joint_turn_update(object, &state->joint1_turn, 1, 0.03f, 0.3f);
    joint_turn_update(object, &state->joint0_turn, 0, 0.03f, 0.3f);
}

/* Opens the measured window and starts the sub-object. */
void spinning_effect_update_todano(Moby *object) {
    SpinningEffectTodanoVars *state = object->pvars;
    s32 index;

    if (object->state == 0) {
        object->state = 1;
        object->update_dist = 0x20;
        object->draw_dist = 0x20;
        state->slot = -1;
    }
    object->rot[2] = FastAddRotations(object->rot[2], DEG(1));
    index = state->slot;
    if (g_sound_state.voices[index].moby != object || g_sound_state.voices[index].state == 0)
        state->slot = PlayMobySound(0, 4, object);
    if (moby_get_hit(object, 0x10000, 0) != 0)
        DeleteMoby(object);
}
