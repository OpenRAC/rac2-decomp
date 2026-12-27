#include "common.h"

#include "structs/pad.h"
#include "pvars/hoverbike_racer.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "game/audio.h"
#include "game/gameplay.h"
#define FLD(base, T, off) (((struct { u8 pad[off]; T v; } *)(base))->v)
extern int g_race_time_ticks;
extern int g_rider_entry_words[];
extern int g_race_state_flag_c_2_l04 __attribute__((sda));
extern Moby *g_hoverbike_linked_moby_pool __attribute__((sda));
extern void hoverboard_update_rider_physics_pal(char *, char *);
extern void racer_update_bike_animation_pal(char *, char *);
extern void racer_update_item_use_pal(char *);
extern void racer_update_trails_pal(void);
extern void racer_update_engine_sounds_pal(char *, char *);
extern float UpdateNearestRoutePoint(char *, char *, char *, char *, int, int);

/* Retargets the hero's entry state (clears its cached pointer record, scales both position records by a quarter), then refreshes each of the 21 linked object slots. */
void hoverbike_update_rider_entry_state_pal(Moby *obj, HoverbikeRacerVars *aux) {
    Moby *rec;
    char *e;
    int *slot;
    int i;
    int none;

    if (g_race_state_flag_c_2_l04 != 0 && g_race_time_ticks < 10 && (g_pad_state.held & PAD_CROSS)) {
        aux->pad_boost_time = 200;
        aux->pad_boost_length = 200;
        if (snd_is_voice_playing_for_owner(obj, aux->boost_voice) == 0) {
            aux->boost_voice = PlayMobySound(15, 4, obj);
        }
        g_race_state_flag_c_2_l04 = 0;
    }
    g_hero.camera_id = 26;
    g_rider_entry_words[0] = 0;
    g_hero.item_select_blocked = 1;
    g_hero.hide_hero = 1;
    g_hero.moby->collision = 0;
    g_hero.quick_drops = 1;
    obj->scale = obj->pclass->scale * 0.25f;
    rec = g_hero.moby;
    rec->scale = rec->pclass->scale * 0.25f;
    hoverboard_update_rider_physics_pal(obj, aux);
    racer_update_bike_animation_pal(obj, aux);
    racer_update_item_use_pal(obj);
    racer_update_trails_pal();
    racer_update_engine_sounds_pal(obj, aux);
    if (obj->state == 3) {
        none = -1;
        racer_find_zone_slot(obj);
        for (slot = (int *)aux->slots_1E4, i = 20; i >= 0; i--) {
            if (*slot != none) {
                Moby *entry = &g_hoverbike_linked_moby_pool[*slot];
                e = entry->pvars;
                FLD(e, float, 0x11C) = UpdateNearestRoutePoint(entry, aux, e + 0x120, e + 0x124, FLD(e, int, 0x160), FLD(e, int, 0x244));
            }
            slot++;
        }
    }
}
