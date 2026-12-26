#include "common.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/particles.h"

#include "pvars/slot.h"
#include "structs/moby.h"
extern int PickAmmoDropItem(char *, int *);
extern char *SpawnWeaponAmmoPickup(float *, int, int, int);
extern u8 *moby_create_effect_at_position(float *, int);
extern void STUB_printf(const char *, ...);
extern char g_str_slot_award[];
extern int g_hovering_object_count __attribute__((sda));
extern int g_one_shot_flag __attribute__((sda));
extern int g_player_bolts __attribute__((sda));
extern void *D_L02_002A52D0[5];
typedef struct {
    char pad0[0x79];
    u8 once;
} Global;
extern Global g_player_stats __attribute__((sda));
extern u8 g_actor_match_key;

/* Re-arms the actor (moby_set_state with 1), builds a random point near it (a, from
   moby_compute_local_point, plus the offset b from math_random_planar_offset) and acts on the mode at +0x5C of
   its state (the one slot_machine_roll_result rolls), through the level's own jump table. Mode 1 starts
   an effect (part_spawn_bolt_pickups). Mode 2 sets the word at +0xA4, decrements g_hovering_object_count and
   changes the actor's state to 5. Mode 3 scales by 0.35 the state of the object SpawnWeaponAmmoPickup
   makes at the point. Mode 4 calls moby_create_effect_at_position and prints g_str_slot_award. Mode 5 runs a
   one-shot (the flag at g_player_stats + 0x79, snd_play_from_global_bank, msg_box_show_short_text_id and g_one_shot_flag) and
   adds 300 to g_player_bolts. Modes 1, 3, 4 and 5 call PlayMobySound with 2 first, any other mode
   with 3. */
void slot_machine_award_prize_pal(Moby *moby) {
    static void *tab[] = { &&c1, &&c2, &&c3, &&c4, &&c5 };
    SlotVars *state = moby->pvars;
    float spawn_point[4];
    float offset[4];
    int ammo_item;
    char *pickup_state;
    unsigned int jump_index;

    moby_set_state(moby, 1, -1);
    math_random_planar_offset(offset, 1.0f);
    moby_compute_local_point(moby, spawn_point, 3.0f, 0.0f, 2.0f);
    FastVecAdd(spawn_point, offset, spawn_point);
    jump_index = state->mode_5C - 1;
    if (jump_index < 5)
        goto *D_L02_002A52D0[jump_index];
    goto other;
c1:
    PlayMobySound(2, 0x20, moby);
    part_spawn_bolt_pickups(moby, 0xF, 0x41, 3, -1, 4, 0.0f);
    goto done;
c2:
    state->has_started = 1;
    g_hovering_object_count--;
    moby_set_state(moby, 5, -1);
    goto done;
c3:
    PlayMobySound(2, 0x20, moby);
    PickAmmoDropItem(moby, &ammo_item);
    pickup_state = *(char **)(SpawnWeaponAmmoPickup(spawn_point, ammo_item, -1, 0) + 0x68);
    FastVecScale(pickup_state, pickup_state, 0.35f);
    goto done;
c4:
    PlayMobySound(2, 0x20, moby);
    moby_create_effect_at_position(spawn_point, 0);
    STUB_printf(g_str_slot_award);
    goto done;
c5:
    PlayMobySound(2, 0x20, moby);
    if (g_player_stats.once == 0) {
        g_player_stats.once = 1;
        snd_play_from_global_bank(1, 0, 0);
        msg_box_show_short_text_id(0x1233, -1);
        g_one_shot_flag = 1;
    }
    g_player_bolts += 300;
    goto done;
other:
    PlayMobySound(3, 0x20, moby);
done:
    return;
}
