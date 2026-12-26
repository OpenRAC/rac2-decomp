#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
extern unsigned char g_unlocked_item_flags[] __attribute__((sda));
extern int FloatToInt(float);
extern float FastSin(float);
extern void moby_set_state(char *, int, int);
extern int IsPointInCuboid(void *, int);
extern int flag_set_first_pending(char *);
extern void cam_lock_entry(int);
extern int ForceClaimNotice(int, int, int);
extern int hero_l13_set_move_state_pal(int, int);
extern float FastAddRotations(float, float);

/* State 0 opens the trigger; state 1 reacts to the hero being on the object, or being in state
 * 0x82 inside its cuboid. Then pulses the object's colour, in the channel the flag selects. */
void warp_ring_trigger_update_pal(Moby *moby)
{
    char *vars = moby->pvars;
    Hero *hero;
    Hero *other;
    int cam_id, cuboid, alpha;
    float turn, pulse;

    switch (moby->state) {
    case 0:
        moby->flags |= MOBY_GLOWS;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (flag_set_first_pending(moby) != 0) {
            cam_id = *(int *)vars;
            if (cam_id != -1) {
                cam_lock_entry(cam_id);
                *(int *)vars = -1;
            }
        }
        hero = &g_hero;
        if (hero->ground_moby == moby && hero->grounded_frames != 0) {
            if (g_unlocked_item_flags[0xC0] != 0) {
                ForceClaimNotice(0xC, 0x1349, 1);
                hero->levitator_timer = 0x8;
                turn = *(float *)(vars + 0xC);
                if (turn != 0.0f)
                    hero->levitator_next_power = turn;
            }
        } else {
            other = &g_hero;
            if (other->state.current == HERO_STATE_LEVITATOR) {
                cuboid = *(int *)(vars + 8);
                if (cuboid >= 0 && IsPointInCuboid(&other->motion, cuboid) != 0)
                    hero_l13_set_move_state_pal(HERO_STATE_FALL, 1);
            }
        }
        break;
    }
    if (moby->in_view != 0) {
        pulse = FastAddRotations(*(float *)(vars + 4), 0.12566373f);
        *(float *)(vars + 4) = pulse;
        alpha = FloatToInt(FastSin(pulse) * 128.0f);
        if (alpha > 0x80)
            alpha = 0x80;
        else if (alpha < 0x20)
            alpha = 0x20;
        if (g_unlocked_item_flags[0xC0] != 0)
            moby->glow_color = (alpha << 8) | 0x80000000;
        else
            moby->glow_color = alpha | 0x80000000;
    }
}

