#include "common.h"
#include "pvars/scripted_light.h"
#include "structs/moby.h"
#include "game/gameplay.h"
#include "game/moby.h"
#include "globals/endako_state.h"

extern u8 *g_moby_record_base __attribute__((sda));
extern s32 g_endako_boss_forced_behaviour __attribute__((sda));
extern u8 *SpawnSpinningSparkParticle(void *p, float f0, float f1, float f2, int z, void *local,
                         float f3, int v, int t);
extern u8 *g_entity_id_lists[];
extern EndakoState g_endako_state;
extern s32 g_game_l03_mode __attribute__((sda));

/* Flashes a scripted light on the target moby during the boss cutscene timeline (PAL). */
void scripted_light_update_pal(Moby *moby) {
    ScriptedLightVars *state = moby->pvars;
    s32 old_count, new_count, rounded, phase;
    s32 red, green, blue;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby->state = 1;
        return;
    case 1: {
        s32 hero_mode = g_game_l03_mode;

        if (hero_mode == 2) {
            if (g_endako_state.mode == 5) {
                if (g_endako_state.timer < 10) {
                    *(u16 *)(g_endako_state.unk_194 + 0x7C) = 0x3F;
                }
            }
            if (g_endako_state.mode == 7) {
                u8 *target = g_endako_state.light_moby;
                if (g_endako_state.timer >= 0x376) {
                    if (g_endako_state.timer < 0x3B3) {
                        old_count = state->ticks;
                        new_count = old_count + 1;
                        state->ticks = new_count;
                        rounded = (new_count > -1) ? new_count : old_count + 4;
                        rounded = (rounded >> 2) << 2;
                        phase = new_count - rounded;
                        if (phase < 3) {
                            red = 0;
                            green = 0;
                            blue = 0;
                        } else {
                            red = 0xB0;
                            green = 0xB0;
                            blue = 0xF0;
                        }
                        set_moby_color(target, red, green, blue);
                        return;
                    }
                }
                if (g_endako_state.timer < 0x395) {
                    state->color = moby_pack_handle(target);
                } else {
                    moby_set_light_color(target, state->color);
                }
            }
        }
        return;
    }
    }
}
