#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "enums/item_id.h"

/* The private data of the object, as far as this file uses it. */
typedef struct WarpTriggerVars {
    /* 0x00 */ u8 pad_00[0x120];
    /* 0x120 */ s32 unk_120;
} WarpTriggerVars;

extern float g_attachment_timer_param __attribute__((sda));

extern void func_2EB590();

extern void func_3238E0(void *, void *, int, int, float);

/* Ticks two timers in the object's data, counts up its age, and refreshes its attached effect. */
void moby_update_timers_attachment(char *moby)
{
    Moby *moby_ptr = moby;
    int vars_addr = (int)moby_ptr->pvars;

    func_2EB590(vars_addr + 0x230);
    func_2EB590(vars_addr + 0x234);
    if (moby_ptr->state_time < 0xFFFF) {
        moby_ptr->state_time += 1;
    }
    func_3238E0(moby_ptr, vars_addr + 0x2A0, 1, 1, g_attachment_timer_param);
}

extern int g_hero_l19_mode __attribute__((sda));
extern u8 g_warp_trigger_flags[] __attribute__((sda));
extern int g_glow_state_flags[4] __attribute__((sda));
extern char *g_linked_object_table[] __attribute__((sda));
extern int g_current_map_index[] __attribute__((sda));
extern u8 g_moby_group_flags[];
extern char g_request_l19_queue[];

extern void func_4239B8(char *a0);
extern void func_30DFE8(char *a0);
extern void func_318240(char *a0, s32 a1, s32 a2);
extern void func_31A620(char *a0);
extern s32 func_31E128(char *a0, s32 a1);
extern s32 func_2F1940(char *a0, s32 a1);
extern void func_32C2E8(char *a0);
extern void func_2F1A88(char *a0);
extern s32 func_36E868(void);
extern void func_31F110(s32 a0);
extern void func_321BB0(s32 a0);
extern void func_2BBFD8(char *a0, char *a1, s32 a2, s32 a3);
extern void func_30FC48(s32 a0);
extern void func_356928(char *a0, char *a1);
extern void func_309FB8(s32 a0, s32 a1);

/* Per-frame update for a warp trigger (class 4711). When triggered it fades the screen and moves the hero to a linked spot. */
void warp_trigger_update(Moby *moby)
{
    WarpTriggerVars *vars = moby->pvars;
    u8 id;

    func_4239B8(moby);
    switch (moby->state) {
    case 0:
        moby->collision = 0;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        if (g_warp_trigger_flags[0] != 0) {
            func_30DFE8(moby);
        } else {
            func_318240(moby, 1, -1);
            func_31A620(moby);
        }
        break;
    case 1:
        if (func_31E128(&g_hero.motion, vars->unk_120) != 0) {
            if (func_2F1940(g_request_l19_queue, 0x96) != 0) {
                func_2F1940(g_request_l19_queue, 0x14);
                func_2F1940(g_request_l19_queue, 0x97);
                func_32C2E8(moby);
                func_2F1A88(g_request_l19_queue);
                func_318240(moby, 2, -1);
            }
        }
        break;
    case 2:
        g_glow_state_flags[1] = 1;
        if (g_hero_l19_mode == 2) {
            moby->in_view = 0;
            moby->flags |= 1;
        }
        if (func_36E868() == 0) {
            g_glow_state_flags[1] = 0;
            func_31F110(0x14);
            func_321BB0(0x14);
            func_2BBFD8(g_linked_object_table[0] + (vars->unk_120 << 7) + 0x30,
                        g_linked_object_table[0] + (vars->unk_120 << 7) + 0x70, 0, 1);
            moby->flags &= 0xFFFE;
            moby->in_view = 1;
            if (moby->mission != 0xFF) {
                id = moby->mission;
                if ((g_moby_group_flags[id + (g_current_map_index[0] << 4)] & 0x80) == 0)
                    func_30FC48(id);
                func_356928(&g_hero.motion, ((char *)&g_hero + 0x80) + 0x10);
                func_309FB8(0, -1);
            } else {
                func_309FB8(0, -1);
            }
            func_30DFE8(moby);
        }
        break;
    }
}

extern float g_warp_trigger_radius __attribute__((sda)), g_warp_trigger_speed_in __attribute__((sda));
extern float g_warp_trigger_speed_out __attribute__((sda)), g_warp_trigger_blend_rate __attribute__((sda));
extern float g_warp_trigger_height_range __attribute__((sda)), g_warp_trigger_reset_value __attribute__((sda));
extern float g_warp_trigger_lift_rate __attribute__((sda));
extern u8 g_moby_nibble_table[];
/* Player stats: the pending bolt credit at +0x1C. */
typedef struct { u8 pad0[0x1C]; int pendingBolts; } PlayerStats;
extern PlayerStats g_player_stats MACRO_ADDR;
extern u8 g_item_enabled_flags[] MACRO_ADDR;
extern int g_warp_triggered_flags[] MACRO_ADDR;
extern void anim_start_blended(void *, int, int, int);
extern void EmitGrelbinGlowSprites(void *);
extern float vec_distance_xy(void *, void *);
extern float math_fabs(float);
extern float vec_length_xy(void *);
extern void FastVecSub(void *, void *, void *);
extern void FastVecAdd(void *, void *, void *);
extern void clamp_vector_length(void *, void *, float);
extern void DeleteMoby(void *);
extern int snd_play_from_class_bank(int, int, void *, int);
extern int snd_play_from_global_bank(int, int, void *);
extern int text_sum_subtitle_lengths(void);
extern void value_set_entry_by_index(int, int);

/* A pickup that floats until the hero is close, then flies to the hero, shrinks, and adds a bolt when it arrives. */
void UpdateHomingCollectible(Moby *object)
{
    float direction[4] __attribute__((aligned(16)));
    u8 *vars = object->pvars;
    float distance, movement, threshold;
    switch (object->state) {
    case 0:
        object->alpha = 0x80;
        object->glow_color = 0xFFAAAAAA;
        object->flags |= 0x800;
        object->state = 1;
        if (object->next_seq) anim_start_blended(object, 0, 0, 0);
        break;
    case 1:
        if (vec_distance_xy(object->position, g_hero.motion.pos) < g_warp_trigger_radius &&
            math_fabs(object->position[2] - g_hero.motion.pos[2]) < g_warp_trigger_height_range) {
            *(float *)vars = g_warp_trigger_reset_value;
            if (object->next_seq != 1) anim_start_blended(object, 1, 0, 20);
            object->anim_speed = *(float *)vars + *(float *)vars;
            object->state = 2;
        }
        if (object->in_view) EmitGrelbinGlowSprites(object);
        break;
    case 2:
        if (object->next_seq != 1) anim_start_blended(object, 1, 0, 20);
        *(float *)vars += (1.0f - *(float *)vars) * g_warp_trigger_blend_rate;
        object->anim_speed = *(float *)vars + *(float *)vars;
        FastVecSub(direction, g_hero.motion.pos, object->position);
        direction[2] += 0.6f;
        distance = vec_length_xy(direction);
        threshold = 0.12f;
        if (g_hero.state.current != HERO_STATE_RIDE)
            movement = g_warp_trigger_speed_in * (*(float *)vars * 0.016666668f);
        else {
            movement = g_warp_trigger_speed_out * (*(float *)vars * 0.016666668f);
            threshold = 0.8f;
        }
        clamp_vector_length(direction, direction, movement);
        FastVecAdd(object->position, object->position, direction);
        if (object->scale > 0.1f || distance < threshold || distance < movement)
            object->scale -= g_warp_trigger_lift_rate * object->pclass->scale;
        if ((distance < movement &&
             object->scale < object->pclass->scale * 0.01f) ||
            g_hero.state.control_mode == HERO_MODE_DYING || g_hero.state.control_mode == HERO_MODE_QUICKSAND ||
            g_hero.state.current == HERO_STATE_DYING || g_hero.state.current == HERO_STATE_STAND_STILL) {
            if (*(u8 **)(vars + 4)) {
                u8 *linked = *(u8 **)(vars + 4);
                int flag_index = *(unsigned short *)(linked + 0xB2);
                if (flag_index & 1) {
                    unsigned char *flag_byte = &g_moby_nibble_table[((short)flag_index >> 1) + (g_current_map_index[0] << 10)];
                    if (((*flag_byte >> 4) & 7) != 7) {
                        *flag_byte += 0x10;
                    }
                } else {
                    unsigned char *flag_byte = &g_moby_nibble_table[((short)flag_index >> 1) + (g_current_map_index[0] << 10)];
                    if ((*flag_byte & 7) != 7) {
                        *flag_byte += 1;
                    }
                }
                DeleteMoby(*(u8 **)(vars + 4));
            }
            g_player_stats.pendingBolts++;
            snd_play_from_class_bank(3, 0, object, 0x11C7);
            DeleteMoby(object);
            if (!text_sum_subtitle_lengths() && !g_item_enabled_flags[ITEM_COMMANDO_SUIT]) {
                g_item_enabled_flags[ITEM_COMMANDO_SUIT] = 1;
                snd_play_from_global_bank(1, 0, 0);
                value_set_entry_by_index(0x1233, -1);
                g_warp_triggered_flags[0] = 1;
            }
            DeleteMoby(object);
        } else EmitGrelbinGlowSprites(object);
        break;
    }
}
