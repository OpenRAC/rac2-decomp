#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SlotTimersVars {
    /* 0x00 */ u8 pad_00[0x2E0];
    /* 0x2E0 */ s16 unk_2E0;
    /* 0x2E2 */ u8 pad_2E2[0x6];
    /* 0x2E8 */ u16 unk_2E8;
    /* 0x2EA */ u8 unk_2EA;
    /* 0x2EB */ u8 pad_2EB[0xD];
    /* 0x2F8 */ void *unk_2F8;
} SlotTimersVars;

/* The private data of the object, as far as this file uses it. */
typedef struct TodanoGuardCreatureVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u8 pad_24[0x58];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ f32 unk_90;
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ u8 pad_98[0x4];
    /* 0x9C */ f32 unk_9C;
    /* 0xA0 */ u8 pad_A0[0x8];
    /* 0xA8 */ s32 unk_A8;
    /* 0xAC */ u8 pad_AC[0x74];
    /* 0x120 */ void *unk_120;
    /* 0x124 */ u8 pad_124[0xC];
    /* 0x130 */ s32 unk_130;
    /* 0x134 */ u8 pad_134[0x8];
    /* 0x13C */ s32 unk_13C;
    /* 0x140 */ s32 unk_140;
    /* 0x144 */ u8 pad_144[0xC];
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ f32 unk_154;
    /* 0x158 */ f32 unk_158;
    /* 0x15C */ f32 unk_15C;
    /* 0x160 */ f32 unk_160;
    /* 0x164 */ u8 pad_164[0x18];
    /* 0x17C */ f32 unk_17C;
    /* 0x180 */ f32 unk_180;
    /* 0x184 */ f32 unk_184;
    /* 0x188 */ u8 pad_188[0x10];
    /* 0x198 */ void *unk_198;
    /* 0x19C */ void *unk_19C;
    /* 0x1A0 */ u8 pad_1A0[0x1A0];
    /* 0x340 */ f32 unk_340[4];
    /* 0x350 */ u8 pad_350[0x14];
    /* 0x364 */ s16 unk_364;
    /* 0x366 */ u8 pad_366[0x2];
    /* 0x368 */ void *unk_368;
    /* 0x36C */ f32 range;
    /* 0x370 */ f32 unk_370;
    /* 0x374 */ u8 pad_374[0x4];
    /* 0x378 */ s32 unk_378;
} TodanoGuardCreatureVars;

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateTodanoSubtitleTriggersVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 cuboid_index_04;
    /* 0x08 */ s32 cuboid_index_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 timer;
} UpdateTodanoSubtitleTriggersVars;

extern u8 *g_moby_list_start __attribute__((sda));

extern u16 *g_moby_l12_group_lists[];

extern s32 g_tourist_wait_counter __attribute__((sda));

extern s32 func_31DEF0(void *arg0, s32 arg1, s32 arg2, s32 arg3);

extern void func_31E1D0(void *arg0, s32 arg1, s32 arg2);

extern void func_2F1958(f32 *buf, u8 *arg1, u8 *arg2);

extern void func_323F98(f32 *buf, f32 x);

extern void func_2F1928(u8 *arg0, u8 *arg1, f32 *buf);

extern void func_321940(u8 *arg0, s32 arg1, f32 x, f32 y);

extern void func_3239B8(void *arg0, void *arg1, s32 arg2, f32 x, f32 y);

extern s32 g_slot_timer_threshold __attribute__((sda));

extern s32 g_guard_cooldown_min __attribute__((sda));

extern s32 g_guard_cooldown_max __attribute__((sda));

extern u16 g_slot_timer_reset_value __attribute__((sda));

extern f32 g_slot_timer_effect_param __attribute__((sda));

extern s32 func_2F15C8(void *arg0);

extern s32 func_31E2E0(s32 arg0, s32 arg1);

extern void func_3296A8(void *arg0, void *arg1, s32 arg2, f32 x, s32 arg3);

/* Walks the measured table of the given index down to its terminator. */
s32 space_tourist_all_idle(s32 list_index) {
    u16 *list_cursor = g_moby_l12_group_lists[list_index];
    u16 packed_id;
    u8 *moby_base;

    if (list_cursor == 0)
        return 1;
    moby_base = g_moby_list_start;
    do {
        u8 *moby_record;
        packed_id = *list_cursor;
        moby_record = moby_base + (packed_id & 0x7FFF) * 0x100;
        if (*(s16 *)(moby_record + 0xAA) == MOBY_CLASS_SPACE_TOURIST) {
            if (*(u8 *)(moby_record + 0x20) != 1)
                return 0;
        }
        list_cursor++;
    } while ((s16)packed_id >= 0);
    return 1;
}

/* Arms the measured sub-object on the first entry. */
void sub_object_start_move(Moby *object, u8 *source_obj, u8 *dims, s32 first_entry) {
    f32 move_vec[4];
    u16 old_flags;

    if (object->next_seq != 0xA)
        func_31DEF0(object, 0xA, 0, 5);
    if (object->unk_BC != 8)
        func_31E1D0(object, 8, 1);
    func_2F1958(move_vec, source_obj, object->position);
    func_323F98(move_vec, 0.16666667f);
    func_2F1928(object->position, object->position, move_vec);
    func_321940(&object->rot[2], 0, *(f32 *)(dims + 8), 0.20943954f);
    if (first_entry != 0) {
        old_flags = object->flags;
        g_tourist_wait_counter = g_tourist_wait_counter + 1;
        object->collision = 0;
        object->flags = (old_flags | 0x41) & 0xEFFF;
        func_3239B8(object, object->position, -1, 1.0f, 0.0f);
        func_31E1D0(object, 1, 0);
    }
}

/* Steps the measured slot timer and restarts the tracked sub-object. */
void slot_timers_update(Moby *object) {
    SlotTimersVars *state = object->pvars;
    u16 age;

    if (state->unk_2EA != 0) {
        state->unk_2EA = 0;
        if (state->unk_2E0 < g_slot_timer_threshold)
            state->unk_2E0 = func_31E2E0(g_guard_cooldown_min, g_guard_cooldown_max);
    }
    if (func_2F15C8(&state->unk_2E0) == 0)
        state->unk_2E8 = g_slot_timer_reset_value;
    func_2F15C8((u8 *)state + 0x2E2);
    func_2F15C8((u8 *)state + 0x2E6);
    func_2F15C8(&state->unk_2E8);
    age = object->state_time;
    if (age <= 0xFFFE)
        object->state_time = age + 1;
    func_3296A8(state->unk_2F8, (u8 *)state + 0x420, 3, g_slot_timer_effect_param, 1);
}

extern u8 *g_tracked_object_ptr __attribute__((sda));

extern u8 *g_second_tracked_object __attribute__((sda));

/* Whether the tracked object is in a state that still counts as open. */
s32 tracked_object_is_open(void) {
    u8 *object = g_tracked_object_ptr;
    s32 result = 1;

    if (object == 0) {
        result = 0;
    } else {
        if (*(u8 *)(object + 0x20) == 6 || *(s8 *)(object + 0x20) < 0
            || *(u8 *)(object + 0x20) == 8)
            result = 0;
    }
    return result;
}

/* The same test, with one more state in the closed set. */
s32 second_tracked_object_is_open(void) {
    u8 *object = g_second_tracked_object;
    s32 result = 1;

    if (object == 0) {
        result = 0;
    } else {
        if (*(u8 *)(object + 0x20) == 6) {
            result = 0;
        } else if (*(u8 *)(object + 0x20) == 5 || *(u8 *)(object + 0x20) == 8
                 || *(s8 *)(object + 0x20) < 0) {
            result = 0;
        }
    }
    return result;
}


extern int FloatToInt(float);
extern void moby_set_state(void *,int,int);
extern void anim_start_blended(void *,int,int,int);
extern float fast_vec_dist(void *,void *);
extern void moby_update_ground_check(void *);
extern int moby_apply_damage_to_object(void *,void *,int);
extern void squirrel_alert_group(void *);
extern int weapon_select_aim_target(void *,int,int,int,float,float);
extern int point_in_path_xy(void *,void *,int,float);
extern void value_set_and_smooth(void *,void *,int,int,float);
extern u8 g_hero_prev_position[];
extern u8 *g_path_zone_table[];
extern float g_guard_zone_range __attribute__((sda));

/* Sets up the object's AI parameters on its first update, then refreshes its target state and
   clears it when the target leaves the object's zone. */
void guard_creature_update(Moby *creature) {
    TodanoGuardCreatureVars *vars=creature->pvars;
    if(!creature->state) {
        creature->pclass->type=5;
        creature->flags|=MOBY_IS_TARGET;
        ((u8 *)vars)[0x48]=FloatToInt(15.0f);((u8 *)vars)[0x4A]=FloatToInt(6.0f);
        ((u8 *)vars)[0x29]=1;
        ((u8 *)vars)[0x70]=8; vars->unk_A8=3; ((u8 *)vars)[0x71]=11; ((u8 *)vars)[0x72]=11;
        ((u8 *)vars)[0x76]=13; ((u8 *)vars)[0x77]=14;
        vars->unk_7C=1.0f/6.0f; vars->unk_80=1.0f/12.0f;
        vars->unk_84=0.0055555557f;
        vars->unk_88=1.0f/120.0f; vars->unk_8C=1.0f/240.0f;
        vars->unk_90=0.5f; vars->unk_94=0.5f; vars->unk_9C=0.4f;
        ((u8 *)vars)[0xCC]=7; ((u8 *)vars)[0xCD]=10; ((u8 *)vars)[0xCE]=7; ((u8 *)vars)[0xCF]=10; ((u8 *)vars)[0xD2]=8; ((u8 *)vars)[0xD3]=12;
        if(vars->range==0) vars->range=16;
        if(vars->unk_370==0) vars->unk_370=24;
        if(vars->unk_140) vars->unk_20=1;
        ((u8 *)vars)[0x28]=3;
        qcopy_nc(vars->unk_340,creature->position);
        vars->unk_198=(u8 *)vars+0x240;vars->unk_19C=(u8 *)vars+0x2C0;
        vars->unk_184=1;vars->unk_154=0.25f;vars->unk_150=0.5f;
        vars->unk_158=0.4f;vars->unk_15C=0.4f;
        vars->unk_160=0.78539824f;vars->unk_180=0.52359885f;
        vars->unk_17C=0.0055555557f;
        if(vars->unk_378!=-1) moby_set_state(creature,14,5);
        else if(vars->unk_13C==-1) {
            moby_set_state(creature,1,0);
            if(creature->next_seq) anim_start_blended(creature,0,0,0);
        } else {
            moby_set_state(creature,9,4);
            if(creature->next_seq!=14) anim_start_blended(creature,14,0,0);
            creature->position[2]+=4;creature->collision=0;
            creature->flags=(creature->flags|(MOBY_HIDDEN | MOBY_NO_ANIM))&0xEFFF;
        }
    }
    if(creature->in_view && fast_vec_dist(creature->position,g_hero_prev_position)<24) {moby_update_ground_check(creature);creature->shadow_range=22;}
    if(moby_apply_damage_to_object(creature,(u8 *)vars+0x60,0)) squirrel_alert_group(creature);
    vars->unk_364=weapon_select_aim_target(creature,-1,0,0,vars->range,3);
    if(vars->unk_120) vars->unk_368=vars->unk_120; else vars->unk_368=g_hero.moby;
    if(vars->unk_364==1) {
        float zone_range=g_guard_zone_range;
        if(vars->unk_130!=-1) {
            u8 *zone_info=g_path_zone_table[vars->unk_130];
            if(!point_in_path_xy(((u8 *)vars->unk_120)+0x10,zone_info+0x10,*(int *)zone_info,zone_range)) vars->unk_364=0;
        }
    }
    value_set_and_smooth(creature,(u8 *)vars+0x3C0,1,1,g_guard_zone_range);
}

/* The subtitle history (src/game/gameplay/subtitle_update_state_machine.c): per record, its play count, the time it was last
   played and the levels it was played in (bit 31: played at all). */
typedef struct {
    unsigned short count, pad;
    unsigned int time, levels;
} SubtitleHistory;
extern int subtitle_request_voice_line(int,int);

/* Plays subtitle lines, each gated on its record in the subtitle history (the record index is
   the second argument of func_00288E18). */

extern SubtitleHistory g_subtitle_history[];
extern u8 g_item_owned_flags[] __attribute__((sda));
extern u32 g_frame_counter;
extern int g_current_map_index[] __attribute__((sda));
extern int IsPointInCuboid(void *,int);
extern int fast_dec_word_timer(void *);

/* Plays subtitle lines, each gated on its record in the subtitle history (the record index is
   the second argument of func_00288E18). */
void UpdateTodanoSubtitleTriggers(Moby *creature) {
    UpdateTodanoSubtitleTriggersVars *vars = creature->pvars;

    switch (creature->state) {
    case 0:
        creature->update_dist = 255;
        vars->timer = -1;
        moby_set_state(creature, 1, -1);
        break;
    case 1:
        if (IsPointInCuboid(&g_hero.motion, *(int *)vars) && (int)g_hero.lock_moby
            && !g_subtitle_history[121].count)
            subtitle_request_voice_line(0xA22, 121);
        if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index_04) && !g_item_owned_flags[ITEM_INFILTRATOR]) {
            if (g_subtitle_history[92].count) {
                u32 now_time = g_frame_counter;
                u32 last_time = g_subtitle_history[92].time;

                if (now_time - last_time > 0x438 || last_time == 0)
                    subtitle_request_voice_line(0xA05, 92);
                else if (last_time < now_time)
                    g_subtitle_history[92].time = now_time;
            } else {
                if (g_subtitle_history[92].count < 65535)
                    g_subtitle_history[92].count++;
                if (g_subtitle_history[92].time < g_frame_counter)
                    g_subtitle_history[92].time = g_frame_counter;
                g_subtitle_history[92].levels = (g_subtitle_history[92].levels | (1u << g_current_map_index[0])) | 0x80000000u;
            }
        }
        if (IsPointInCuboid(&g_hero.motion, vars->cuboid_index_08)) {
            u8 *watched = g_moby_list_start + (vars->unk_0C << 8);

            if (watched && *(s16 *)(watched + 0xAA) == 0xFB8 /* moby class 4024 */ && watched[0x20] != 254 && watched[0x20] != 253) {
                if (vars->timer < 0)
                    vars->timer = 0x2A30;
                else if (!vars->timer) {
                    u32 seen_before = g_subtitle_history[93].levels & (1 << g_current_map_index[0]);

                    if (!seen_before)
                        subtitle_request_voice_line(0xA06, 93);
                }
            }
        }
        if (g_item_owned_flags[ITEM_ARMOR_MAGNETIZER] && g_hero.state.current != HERO_STATE_STAND_STILL) {
            u32 seen_before = g_subtitle_history[127].levels & (1 << g_current_map_index[0]);

            if (!seen_before)
                subtitle_request_voice_line(0xA28, 127);
        }
        if (vars->timer >= 0)
            fast_dec_word_timer(&vars->timer);
        break;
    }
}
