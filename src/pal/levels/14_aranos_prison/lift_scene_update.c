#include "common.h"
#include "structs/cuboid.h"
#include "globals/player_stats.h"
#include "structs/music.h"
#include "units.h"
#include "pal_frames.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "enums/hero_state.h"
#include "enums/item_id.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "vector_math.h"
#include "pvars/lift_scene.h"
#include "game/render.h"
#include "game/hero.h"
#include "structs/hero.h"

/* lift_scene_update_pal, the PAL copy of lift_scene_update: the same C, where the fade length 0x7D
   becomes 0x68 and both timers take the 50 Hz scale, the fade timer first. */
extern Cuboid *g_cuboids_l14 __attribute__((sda));
extern Moby *g_moby_pool_start_l14 __attribute__((sda));
/* The 0x100-byte entity record, with only the fields this function uses. */
typedef struct {
    char pad00[0x24];
    char *info;                 /* 0x24 */
    char pad28[0xC];
    unsigned short flags;       /* 0x34 */
    char pad36[0x62];
    int target;                 /* 0x98 */
} PrisonLiftEntity;

extern int g_lift_l14_scene_flag;
extern char g_lift_module_handler_arg[];
extern u8 g_moby_group_flags[];
extern int g_current_map_index __attribute__((sda));
extern PlayerStats g_player_stats __attribute__((sda));
extern int g_current_game_mode_alt __attribute__((sda));
extern int g_notice_style_l14 __attribute__((sda));
extern int g_notice_owner_l14 __attribute__((sda));
extern unsigned char g_item_owned_flags[] __attribute__((sda));
extern unsigned char g_help_unlocked_flags[] __attribute__((sda));
extern u8 g_lift_scene_flag;

extern void hero_reset_position_and_direction_pal(void *, void *, int, int);
extern void moby_activate_group_entities(void *);
extern int level_l00_call_module_handler_with_arg_10(int, int);
extern void SetHeroMode_pal(int, int, void *);
extern void part_update_slot_triggered_record_pal(void *);
extern int guard_is_defeated(void *);
extern int lift_is_moving(void *);
extern void lift_request_start(void *);
extern void lift_set_moving_state(void *);
extern s32 hero_l00_set_move_state_pal(int, int);
extern void snd_queue_level_jingle(char *);

/* Runs the prison lift scene (PAL): sets up the checkpoint by progress, moves the hero through the lift, panel and guard stages, then fades the music and plays the end scene. */
void lift_scene_update_pal(Moby *moby) {
    LiftSceneVars *state = moby->pvars;
    Moby *lift = &g_moby_pool_start_l14[state->lift];
    Moby *panel = &g_moby_pool_start_l14[state->panel];
    Moby *guard = &g_moby_pool_start_l14[state->guard];
    VecQuad pos;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        state->fade_length = 0x68;
        if (g_moby_group_flags[state->text5_c + g_current_map_index * 16] & 0x80) {
            if (IsPointInCuboid(g_hero.motion.pos, state->enter_trigger)) {
                hero_reset_position_and_direction_pal(g_cuboids_l14[state->door_camera].position,
                                  g_cuboids_l14[state->door_camera].rotation, 0, 1);
                g_hero.pack_disabled = 0;
                g_item_owned_flags[ITEM_HELI_PACK] = 1;
                g_help_unlocked_flags[2] = 1;
                g_item_owned_flags[ITEM_THRUSTER_PACK] = 1;
                g_help_unlocked_flags[3] = 1;
            }
            if (g_moby_group_flags[state->zone60 + g_current_map_index * 16] & 0x80) {
                moby_activate_group_entities(moby);
                moby_set_flag_bit(&g_moby_pool_start_l14[state->door], 1);
            }
            moby_set_state(moby, 7, -1);
        } else {
            g_hero.pack_disabled = 1;
            g_item_owned_flags[ITEM_HELI_PACK] = 0;
            g_help_unlocked_flags[2] = 0;
            g_item_owned_flags[ITEM_THRUSTER_PACK] = 0;
            g_help_unlocked_flags[3] = 0;
            if (g_moby_group_flags[state->text58 + g_current_map_index * 16] & 0x80) {
                moby_activate_group_entities(moby);
                moby_set_state(moby, 5, -1);
            } else if (g_moby_group_flags[state->text64 + g_current_map_index * 16] & 0x80) {
                moby_activate_group_entities(moby);
                moby_set_state(moby, 4, -1);
            } else if (g_moby_group_flags[state->text54 + g_current_map_index * 16] & 0x80) {
                moby_set_state(moby, 3, -1);
            } else if (g_lift_l14_scene_flag != 0) {
                moby_set_state(moby, 1, -1);
            } else {
                moby_set_state(moby, 2, -1);
            }
        }
        break;
    case 1:
        if (IsPointInCuboid(g_hero.motion.pos, state->enter_trigger)) {
            level_l00_call_module_handler_with_arg_10((int)g_lift_module_handler_arg, 1);
            g_notice_style_l14 = 2;
            g_notice_owner_l14 = 8;
            if (g_pad_state.pressed & PAD_TRIANGLE)
                moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (flag_set_first_pending(moby)) {
            Moby *liftNow = &g_moby_pool_start_l14[state->lift];
            hero_reset_position_and_direction_pal(liftNow->position, liftNow->rot, 0x6F, 1);
            SetHeroMode_pal(1, 0x3F, liftNow);
            if (g_music_state.primary.track != state->music7_c)
                script_queue_keyed_request(state->music7_c, state->music88);
        }
        part_update_slot_triggered_record_pal(moby);
        if (guard_is_defeated(guard)) {
            g_lift_scene_flag = 1;
            moby_mark_table_entry_flagged(state->text54);
            level_capture_checkpoint_state(moby->rot, moby->rot);
            state->next_state = 3;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 3:
        if (flag_set_first_pending(moby)) {
            hero_reset_carried_objects(0);
            hero_reset_position_and_direction_pal(moby->position, moby->rot, 0, 1);
            moby_activate_group_entities(moby);
            g_hero.health.hp = *(int *)g_player_stats.unk_000;
            if (g_music_state.primary.track != state->music80)
                script_queue_keyed_request(state->music80, state->music88);
        }
        if (lift_is_moving(&g_moby_pool_start_l14[state->panel])) {
            moby_mark_table_entry_flagged(state->text64);
            level_capture_checkpoint_state(guard->position, guard->rot);
            state->next_state = 4;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 4:
        if (flag_set_first_pending(moby)) {
            Moby *beam;
            lift_request_start(panel);
            if (guard != 0 && guard->state != MOBY_FREE && guard->state != MOBY_DELETED)
                DeleteMoby(guard);
            beam = &g_moby_pool_start_l14[state->beam];
            beam->collision = 0;
            beam->flags = (beam->flags | 0x41) & ~0x1000;
            hero_reset_position_and_direction_pal(guard->position, guard->rot, 0x6F, 1);
            SetHeroMode_pal(1, 0x3F, lift);
            if (g_music_state.primary.track != state->music7_c)
                script_queue_keyed_request(state->music7_c, state->music88);
        }
        part_update_slot_triggered_record_pal(moby);
        if (IsPointInCuboid(g_hero.motion.pos, state->exit_trigger)) {
            moby_mark_table_entry_flagged(state->text58);
            level_capture_checkpoint_state(&pos, panel->rot);
            state->next_state = 5;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 5:
        if (flag_set_first_pending(moby)) {
            Moby *beam;
            DeleteMoby(lift);
            beam = &g_moby_pool_start_l14[state->beam];
            beam->flags = (beam->flags & ~0x41) | 0x1000;
            beam->collision = *(int *)((char *)beam->pclass + 0x10);
            qcopy(&pos, g_cuboids_l14[state->gate_camera].position);
            if (g_hero.vehicle_mode == HERO_AS_CLANK)
                hero_reset_carried_objects(0);
            hero_reset_position_and_direction_pal(&pos, g_cuboids_l14[state->gate_camera].rotation, 0, 1);
            lift_set_moving_state(panel);
            g_hero.health.hp = *(int *)g_player_stats.unk_000;
            if (g_music_state.primary.track != state->music80)
                script_queue_keyed_request(state->music80, state->music88);
        }
        if (g_current_game_mode_alt != 2 && g_moby_pool_start_l14[state->switch_entity].state > 0x80) {
            moby_mark_table_entry_flagged(state->text5_c);
            level_capture_checkpoint_state(g_cuboids_l14[state->door_camera].position,
                          g_cuboids_l14[state->door_camera].rotation);
            g_item_owned_flags[ITEM_HELI_PACK] = 1;
            g_help_unlocked_flags[2] = 1;
            g_item_owned_flags[ITEM_THRUSTER_PACK] = 1;
            g_help_unlocked_flags[3] = 1;
            g_hero.pack_disabled = 0;
            moby_set_state(moby, 7, -1);
        }
        break;
    case 6:
        if (flag_set_first_pending(moby)) {
            state->fade_timer = PAL_FRAMES(state->fade_length) * 2;
            state->wait_timer = PAL_FRAMES(state->fade_length);
            hero_l00_set_move_state_pal(HERO_STATE_STAND_STILL, 1);
        }
        if (fast_dec_word_timer(&state->wait_timer))
            moby_set_state(moby, state->next_state, -1);
        break;
    case 7:
        if (flag_set_first_pending(moby))
            state->frames = 0;
        if (g_current_game_mode_alt != 2 && state->frames >= 6 && g_music_state.primary.track != state->music84)
            script_queue_keyed_request(state->music84, state->music88);
        state->frames++;
        break;
    default:
        break;
    }
    if (state->fade_timer != 0) {
        fast_dec_word_timer(&state->fade_timer);
        state->volume = FastSin((float)state->fade_timer * (PI / 2) / (float)state->fade_length);
        gfx_add_draw_callback_third((void (*)(void *))snd_queue_level_jingle, moby);
    }
}
