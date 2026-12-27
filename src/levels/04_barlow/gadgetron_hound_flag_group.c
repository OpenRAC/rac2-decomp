#include "common.h"
#include "globals/scene_playback_state.h"
#include "structs/camera.h"
#include "units.h"
#include "pvars/barlow_tribesman.h"
#include "enums/game_mode.h"
#include "pvars/barlow_effect_burst.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/particles.h"
#include "game/math.h"
#include "game/render.h"
#include "globals/conversation_entry_list.h"
#include "pvars/gadgetron_hound.h"

extern u8 *g_moby_group_lists_l04[];
extern Moby *g_moby_pool_start_l04 __attribute__((sda));

/* Projects the object into the screen, and while its position is inside the
   view asks the level's cursor helper to follow it. */

/* walks the entry's two-byte id list and flags each live object of one class */
/* Goes through the objects in this object's group and flags every Gadgetron Hound in it so it reacts. */
void gadgetron_hound_flag_group(Moby *object) {
    Moby *mobyPool;
    u8 *idList;
    u16 *idPtr;
    Moby *other;

    if (object->group == 0xFF)
        return;
    idList = g_moby_group_lists_l04[object->group];
    if (idList == 0)
        return;
    idPtr = (u16 *)idList;
    mobyPool = g_moby_pool_start_l04;
    for (;;) {
        other = (char *)&mobyPool->bsphere[((*idPtr & 0x7FFF)) * 64];
        if ((s8)(s8)other->state >= 0) {
            if (other->oclass == MOBY_CLASS_GADGETRON_HOUND_OF_CUDDLY_DEATH) {
                ((GadgetronHoundVars *)other->pvars)->was_hit = 1;
            }
        }
        if ((s16)*idPtr < 0)
            break;
        idPtr++;
    }
}

/* same walk, one class flag and a visit counter instead */
/* Goes through the objects in this object's group and flags every Tribesman in it and counts how many times this was done. */
void tribesman_flag_group(Moby *object) {
    Moby *mobyPool;
    u8 *idList;
    u16 *idPtr;
    Moby *other;

    if (object->group == 0xFF)
        return;
    idList = g_moby_group_lists_l04[object->group];
    if (idList == 0)
        return;
    idPtr = (u16 *)idList;
    mobyPool = g_moby_pool_start_l04;
    for (;;) {
        other = (char *)&mobyPool->bsphere[((*idPtr & 0x7FFF)) * 64];
        if ((s8)(s8)other->state >= 0) {
            if (other->oclass == MOBY_CLASS_TRIBESMAN) {
                BarlowTribesmanVars *vars = other->pvars;
                vars->was_hit = 1;
                vars->start_path_count += 1;
            }
        }
        if ((s16)*idPtr < 0)
            break;
        idPtr++;
    }
}

extern u16 **g_instance_groups_l04;
extern u8 *g_tie_table_l04;
extern u8 g_barlow_burst_scatter_a[8] __attribute__((sda));
extern u8 g_barlow_burst_scatter_b[8] __attribute__((sda));
extern u8 g_barlow_burst_scatter_c[8] __attribute__((sda));
extern s32 g_barlow_burst_scatter_param __attribute__((sda));

/* Integer and float arguments take separate registers, so the interleaving below changes no
   register, only the order the caller loads them in; this is the measured order. */

extern s32 g_current_game_mode_l04;
extern u8 g_cheats;
extern u8 g_cutscene_scratch_d_l04;
extern u8 g_effect_reset_byte_b;
extern f32 g_effect_match_values_l04;
extern f32 g_effect_scale_y;
extern f32 g_effect_scale_z;

/* barlow_linked_fade_out_update reads g_current_map_index through $gp; it is in
   src/levels/04_barlow/barlow_linked_fade_out_update.c. */

extern ScenePlaybackState g_scene_playback_state_l04;

/* Walks the level's list of objects and, for the one with the object's own id, asks the
   level's helper to clear it and sets the level's three timers. */
void conversation_clear_target_on_talk(Moby *object) {
    u32 *entry;
    s32 i;

    if (g_current_game_mode_l04 == GAME_MODE_CUTSCENE) {
        if (g_cheats != 0) {
            for (i = 0; i < g_scene_playback_state_l04.count; i++) {
                entry = (u32 *)g_scene_playback_state_l04.objects[i];
                if (((Moby *)entry)->oclass == object->oclass) {
                    if (g_effect_reset_byte_b == 0) {
                        AttachManipulator(entry, 0, &g_cutscene_scratch_d_l04);
                        g_effect_match_values_l04 = 2.75f;
                        g_effect_scale_y = 2.75f;
                        g_effect_scale_z = 2.75f;
                    }
                }
            }
        }
    }
}

/* State 0 arms the object and moves it to state 1; state 1 moves to state 2 once moby_get_hit
   finds a match while the state word is clear; state 2 makes the three SpawnExplosionEffects calls,
   sets bit 2 of byte +0x1E of every entity of the group at +4 and calls DeleteMoby. */
void barlow_effect_burst_update(Moby *object)
{
    BarlowEffectBurstVars *state = object->pvars;
    f32 A[4] __attribute__((aligned(16)));
    f32 B[4] __attribute__((aligned(16)));
    u16 *idPtr;
    u8 *entity;

    switch (object->state) {
    case 0:
        object->in_view = 0;
        object->flags |= MOBY_HIDDEN;
        moby_set_state(object, 1, -1);
        break;
    case 1:
        if (moby_get_hit(object, 0x4010000, 0) != 0) {
            if (state->unk_00 == 0)
                moby_set_state(object, 2, -1);
        }
        object->hit_slot = 0xFF;
        break;
    case 2:
        ScatterObjectPieces(object, g_barlow_burst_scatter_a, g_barlow_burst_scatter_b, g_barlow_burst_scatter_c, 0x7F, 0,
                          g_barlow_burst_scatter_param, 1, 0xFFFF, 0xFF, 0);
        part_spawn_scaled_bolts(object, 5, 0.0f);
        *(VecQuad *)A = 0;
        A[2] = PER_SEC(10);
        vec_local_offset_to_world(object, B, 0.0f, 0.0f, 4.0f);
        SpawnExplosionEffects(object, A, B, 0.0f, 0.0f, 50, 10, 10, 3.0f, 1.0f, 9.0f, 2.25f, -1, 15.0f, 1, 7,
                      -1, 0, 0x810001);
        SpawnExplosionEffects(object, A, B, 0.0f, 0.0f, 5, 1, 1, 0.0f, 0.0f, 9.0f, 2.25f, -1, 0.0f, 0, 0, -1,
                      1, 0x810001);
        SpawnExplosionEffects(object, A, B, 0.0f, 0.0f, 5, 1, 1, 0.0f, 0.0f, 9.0f, 2.25f, -1, 0.0f, 0, 0, -1,
                      2, 0x810001);
        if (state->light_list != 0) {
            for (idPtr = g_instance_groups_l04[state->light_list];
                 idPtr != 0 &&
                 ((idPtr != 0 && (s16)idPtr[-1] >= 0) || idPtr == g_instance_groups_l04[state->light_list]);
                 idPtr++) {
                entity = g_tie_table_l04 + ((*idPtr & 0x7FFF) << 5);
                if (entity == 0)
                    break;
                entity[0x1E] |= 4;
            }
        }
        DeleteMoby(object);
        break;
    }
}
