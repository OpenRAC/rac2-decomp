#include "common.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/gameplay.h"

#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/pad.h"
typedef struct {
    char pad[0x1454];
    short timer;
} TimerState;
extern int hero_get_movement_mode_pal(void);
extern void hero_l00_update_state_machine_pal(void);
extern void hero_update_collision_capsule_pal(void);
extern void hero_probe_ground_and_ledge_pal(void);
extern void hero_l00_update_timers_pal(void);
extern float hero_get_stick_magnitude(void);

/* Updates input and history rings, then refreshes the hero's movement matrices. */
void UpdateHeroInputAndHistory_pal(void)
{
    Hero *p;
    int bits;

    qcopy(g_hero.saved_pos, ((char *)&g_hero + 0x2030) - 0x1fb0);
    if (g_pad_state.held & (PAD_L2 | PAD_R2)) {
        if (((TimerState *)(&g_hero))->timer <= 0)
            ((TimerState *)(&g_hero))->timer = 1;
    } else {
        FastDecTimer(((char *)&g_hero + 0x2030) - 0xbdc);
    }
    p = ((Hero *)&g_hero);
    if (p->state.current == 16)
        p->locked_on = 0;
    {
        int active = hero_get_movement_mode_pal();
        p->stick_x = g_pad_state.analog[2];
        p->gravity_mode = active;
        p->stick_y = g_pad_state.analog[3];
    }
    p->moby_ahead = 0;
    p->raw_stick_magnitude = hero_get_stick_magnitude();
    if (vec_length_xy(&p->stick_x) < 0.25f) {
        bits = g_pad_state.raw_held;
        {
            int right = (bits >> 13) & 1;
            int left = (bits >> 15) & 1;
            int down = (bits >> 14) & 1;
            int up = (bits >> 12) & 1;
            left = right - left;
            up = down - up;
            p->stick_x = left;
            p->stick_y = up;
        }
    }
    p->stick_magnitude = hero_get_stick_magnitude();
    hero_l00_update_state_machine_pal();
    p->yaw_history[p->yaw_history_index] = p->motion.rot[2];
    p->yaw_history_index = (p->yaw_history_index + 1) % 32;
    if (++p->yaw_history_count > 32)
        p->yaw_history_count = 32;
    {
        VecQuad *history = ((VecQuad *)&p->pos_history[0][0]);
        /* The next accesses update the ring counters, outside the copied vector. */
        qcopy_nc(&history[p->pos_history_index], (char *)p + 0x80);
    }
    p->pos_history_index = (p->pos_history_index + 1) % 32;
    if (++p->pos_history_count > 32)
        p->pos_history_count = 32;
    euler_to_matrix(p, (char *)p + 0x90);
    set_identity_matrix((char *)p + 0x40);
    matrix_from_basis_rows((char *)p + 0x40, p);
    hero_update_collision_capsule_pal();
    hero_probe_ground_and_ledge_pal();
    hero_l00_update_timers_pal();
}
