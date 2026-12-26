#include "common.h"
#include "structs/voice.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SiberiusGroupEntityVars {
    /* 0x00 */ u8 pad_00[0x2E];
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 pad_2F[0x1];
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ u8 pad_34[0x14];
    /* 0x48 */ u8 unk_48;
    /* 0x49 */ u8 pad_49[0x1];
    /* 0x4A */ u8 unk_4A;
    /* 0x4B */ u8 pad_4B[0x15];
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 pad_61[0x1F];
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ s32 unk_84;
    /* 0x88 */ u8 pad_88[0x4];
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ u8 pad_90[0x8];
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ u8 pad_9C[0xC];
    /* 0xA8 */ f32 unk_A8;
    /* 0xAC */ f32 unk_AC;
    /* 0xB0 */ u8 pad_B0[0x17];
    /* 0xC7 */ u8 unk_C7;
    /* 0xC8 */ u8 pad_C8[0x58];
    /* 0x120 */ f32 unk_120;
    /* 0x124 */ s32 unk_124;
    /* 0x128 */ u8 pad_128[0x18];
    /* 0x140 */ f32 accel_step_140;
    /* 0x144 */ f32 accel_step_144;
    /* 0x148 */ f32 unk_148;
    /* 0x14C */ u8 pad_14C[0xC];
    /* 0x158 */ s32 unk_158;
    /* 0x15C */ u8 pad_15C[0xB8];
    /* 0x214 */ s32 unk_214;
    /* 0x218 */ s16 unk_218;
    /* 0x21A */ u8 pad_21A[0x6];
    /* 0x220 */ f32 unk_220[4];
    /* 0x230 */ u8 pad_230[0x30];
    /* 0x260 */ s32 unk_260;
    /* 0x264 */ s32 sound;
} SiberiusGroupEntityVars;

extern int FloatToInt(float);
extern void moby_set_state(char *, int, int);
extern float fast_vec_dist(void *, void *);
extern void moby_update_ground_check(char *);
extern int PlayMobySound(int, int, char *);
extern int moby_apply_damage_to_object(char *, void *, int);
extern void entity_set_group_alert_a(char *);
extern void entity_handle_death_or_respawn(char *);
extern void entity_follow_platform(char *);
/* Returns int (src/game/weapons/weapon_select_aim_target.c); the call's result register shapes the allocation after it. */
extern int weapon_select_aim_target(char *, int, void *, int, float, float);

/* Two tuning values: the first scaled by 1/3600, the second by 1/60. */
extern float g_group_entity_accel_step __attribute__((sda));
extern float g_group_entity_speed_limit __attribute__((sda));
extern char g_hero_position_block[];
/* The sound slots, 0x70 bytes each. */
extern SoundVoices g_sound_state;

/* In state 0, set up the object's state block (offsets in ascending order, with +0x98 first and
   +0x30 last, as retail's store schedule requires). Then: within 24 units of D_L07_001B9200 while
   +0x31 is set, call func_002A93B0; restart the sound when its slot no longer belongs to the
   object; run func_L07_003E5AC8 and func_L07_003E5D80 on a func_002B0ED8 count of two or more or
   when +0x2E is 2; and follow the platform at +0x260 unless the state byte is 8. */
/* Sets up the group entity on its first frame, then keeps its sound, alert checks and platform
   following going. */
void group_entity_base_update(Moby *moby)
{
    SiberiusGroupEntityVars *vars = moby->pvars;
    VoicePoolRow *slot;
    float accel_step, speed_limit;

    if (moby->state == 0) {
        vars->unk_48 = FloatToInt(15.0f);
        vars->unk_4A = FloatToInt(2.4f);
        vars->unk_60 = 7;
        vars->unk_2E = 1;
        vars->unk_C7 = 1;
        accel_step = g_group_entity_accel_step;
        speed_limit = g_group_entity_speed_limit;
        accel_step *= 0.00027777778f;
        speed_limit *= 0.016666667f;
        vars->unk_98 = 3;
        vars->unk_80 = 0.5f;
        vars->unk_84 = 0;
        vars->unk_8C = 0.15f;
        vars->unk_A8 = 1.0f;
        vars->unk_AC = 1.0f;
        vars->unk_120 = 0.45f;
        vars->unk_124 = 0;
        vars->accel_step_140 = accel_step;
        vars->accel_step_144 = accel_step;
        vars->unk_148 = speed_limit;
        vars->unk_158 |= 0x15;
        vars->unk_30 = 0;
        qcopy(vars->unk_220, moby->position);
        if (vars->unk_218)
            moby_set_state(moby, 1, 0);
        else {
            moby->collision = 0;
            moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
            moby_set_state(moby, 8, 4);
        }
    }
    if (moby->in_view && fast_vec_dist(moby->position, g_hero_position_block) < 24.0f) {
        moby_update_ground_check(moby);
        moby->shadow_range = 22;
    }
    if (moby->behavior != 4) {
        slot = VOICE_ROW(vars->sound);
        if ((char *)slot->voice.moby != moby || !slot->voice.state)
            vars->sound = PlayMobySound(1, 4, moby);
    }
    if (moby_apply_damage_to_object(moby, (char *)vars + 0x50, 0) >= 2 || vars->unk_2E == 2) {
        entity_set_group_alert_a(moby);
        entity_handle_death_or_respawn(moby);
    }
    weapon_select_aim_target(moby, vars->unk_214, 0, 0, 0.0f, 0.0f);
    if (vars->unk_260 && moby->state != 8)
        entity_follow_platform(moby);
}
