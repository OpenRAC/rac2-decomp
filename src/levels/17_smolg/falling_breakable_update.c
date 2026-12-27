#include "common.h"
#include "structs/collision.h"
#include "units.h"
#include "pvars/falling_breakable.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/animation.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"

extern float g_falling_breakable_rate __attribute__((sda));
extern CollisionHit g_collision_hit_l17 NOT_SDA;
extern unsigned char g_breakable_model_index[];
extern char *g_moby_classes_l17[];
/* Updates an object that falls to the ground. When it is hit it turns into its next form and
   later disappears. */
void falling_breakable_update(Moby *moby) {
    union { VecQuad q; float f[4]; } old_position, delta;
    FallingBreakableVars *vars = moby->pvars;
    float ground;
    unsigned char model_index;
    old_position.q = *(VecQuad *)moby->position;
    switch (moby->state) {
    case 0:
        if (vars->respawn_group != -1) {
            ground = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            vars->hit_moby = g_collision_hit_l17.moby;
            if (ground < moby->position[2]) {
                vars->fall_speed += g_falling_breakable_rate * PER_SEC_SQ(1);
                moby->position[2] -= vars->fall_speed;
            } else {
                vars->fall_speed = 0;
                moby->position[2] = ground;
            }
        }
        break;
    case 1:
        if (moby->seq == 1 && (moby->anim_flags & MOBY_ANIM_ENDED)) {
            moby->oclass = 0x921;
            model_index = g_breakable_model_index[0];
            moby->class_slot = model_index;
            moby->pclass = g_moby_classes_l17[moby->class_slot];
            moby->collision = moby->pclass->collision;
            anim_start_immediate(moby, 0, 0);
            moby->state = 2;
            if (vars->respawn_group != -1) vars->respawn_delay = 600;
        }
        break;
    case 2:
        if (vars->respawn_group != -1 && fast_dec_word_timer(&vars->respawn_delay)) {
            DeleteMoby(moby);
            return;
        }
        break;
    }
    FastVecSub(&delta, moby->position, &old_position);
    moby_ride_from_poses(&vars->ride, &delta, moby->rot, moby->rot);
}
