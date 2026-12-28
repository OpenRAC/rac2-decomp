#include "common.h"
#include "enums/text_id_jp.h"
#include "structs/path.h"
#include "structs/camera.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/camera_point_actor.h"
#include "pvars/combat_actor.h"
#include "pvars/maktar_path_follower.h"
#include "pvars/slot.h"
#include "pvars/brawler_legs.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/camera.h"
#include "game/animation.h"
#include "game/particles.h"
#include "structs/impact.h"
#include "globals/player_stats.h"
#include "enums/skill_point.h"

extern void msg_box_show_short_text_id_jp(int first, int second);

extern u8 *moby_create_effect_at_position(float *, int);
extern void STUB_printf(const char *, ...);
extern char g_str_slot_award[];
extern int g_hovering_object_count __attribute__((sda));
extern int g_scene_trigger_flag_l02 __attribute__((sda));
extern int g_player_bolts __attribute__((sda));

extern PlayerStats g_player_stats __attribute__((sda));

/* Re-arms the actor (moby_set_state with 1), builds a random point near it (a, from
   moby_compute_local_point, plus the offset b from math_random_planar_offset) and acts on the mode at +0x5C of
   its state (the one slot_machine_roll_result rolls). Mode 1 starts
   an effect (part_spawn_bolt_pickups). Mode 2 sets the word at +0xA4, decrements g_hovering_object_count and
   changes the actor's state to 5. Mode 3 scales by 0.35 the state of the object SpawnWeaponAmmoPickup
   makes at the point. Mode 4 calls moby_create_effect_at_position and prints g_str_slot_award. Mode 5 runs a
   one-shot (SKILL_POINT_CLANK_NEEDS_A_NEW_PAIR_OF_SHOES, snd_play_from_global_bank, msg_box_show_short_text_id and g_scene_trigger_flag_l02) and
   adds 300 to g_player_bolts. Modes 1, 3, 4 and 5 call PlayMobySound with 2 first, any other mode
   with 3. */
void slot_machine_award_prize_jp(Moby *actor) {
    SlotVars *state = actor->pvars;
    float spawn_point[4];
    float random_offset[4];
    int ammo_item;
    char *pickup_velocity;
    unsigned int prize_mode;

    moby_set_state(actor, 1, -1);
    math_random_planar_offset(random_offset, 1.0f);
    moby_compute_local_point(actor, spawn_point, 3.0f, 0.0f, 2.0f);
    FastVecAdd(spawn_point, random_offset, spawn_point);
    prize_mode = state->mode_5C - 1;
    switch (prize_mode) {
    case 0:
        PlayMobySound(2, 0x20, actor);
        part_spawn_bolt_pickups(actor, 0xF, 0x41, 3, -1, 4, 0.0f);
        return;
    case 1:
        state->has_started = 1;
        g_hovering_object_count--;
        moby_set_state(actor, 5, -1);
        return;
    case 2:
        PlayMobySound(2, 0x20, actor);
        PickAmmoDropItem(actor, &ammo_item);
        pickup_velocity = *(char **)(SpawnWeaponAmmoPickup(spawn_point, ammo_item, -1, 0) + 0x68);
        FastVecScale(pickup_velocity, pickup_velocity, 0.35f);
        return;
    case 3:
        PlayMobySound(2, 0x20, actor);
        moby_create_effect_at_position(spawn_point, 0);
        STUB_printf(g_str_slot_award);
        return;
    case 4:
        PlayMobySound(2, 0x20, actor);
        if (g_player_stats.skill_points[SKILL_POINT_CLANK_NEEDS_A_NEW_PAIR_OF_SHOES] == 0) {
            g_player_stats.skill_points[SKILL_POINT_CLANK_NEEDS_A_NEW_PAIR_OF_SHOES] = 1;
            snd_play_from_global_bank(1, 0, 0);
            msg_box_show_short_text_id_jp(TEXT_YOU_GOT_A_SKILL_POINT, -1);
            g_scene_trigger_flag_l02 = 1;
        }
        g_player_bolts += 300;
        return;
    default:
        PlayMobySound(3, 0x20, actor);
        return;
    }
}
