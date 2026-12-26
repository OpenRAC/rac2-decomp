#include "names.h"
/* Advances the phase and restores the complete saved position before the height update. */
#include "common.h"
#include "structs/moby.h"
#include "pvars/yeedil_turret.h"

typedef int TI128 __attribute__((mode(TI)));

extern float g_turret_bob_amplitude __attribute__((sda));
extern float g_turret_bob_phase __attribute__((sda));
extern float g_turret_bob_amount __attribute__((sda));

extern float FastAddRotations(float, float);
extern float FastSin(float);
extern void part_queue_ground_shadow(char *, float);
extern void turret_turn_toward_target(char *);

/* Ends each turret frame: counts the frame, bobs the turret up and down, and turns its aim. */
void turret_update_bob_aim(Moby *moby) {
    YeedilTurretVars *state = moby->pvars;
    u16 frame = moby->state_time;
    float phase;

    moby->state_time = frame + 1;
    if (moby->in_view) {
        qcopy(moby->position, state->unk_180);
        phase = g_turret_bob_phase;
        phase = FastAddRotations(state->phase, phase * 0.000290888245f);
        state->phase = phase;
        phase = FastSin(phase);
        {
            float amount = g_turret_bob_amount;
            moby->position[2] = moby->position[2] + g_turret_bob_amplitude * phase;
            part_queue_ground_shadow(moby, amount);
        }
    }
    if (((moby->flags) ^ 1) & 1) {
        turret_turn_toward_target(moby);
    }
}
