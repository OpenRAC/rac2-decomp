#include "common.h"
#include "moby_classes.h"
#include "pvars/joba_enemy3.h"
#include "structs/moby.h"
#include "game/animation.h"
#include "game/moby.h"
#include "game/audio.h"

extern void arena_give_back_attack_turn_l11(unsigned char *object, int class_id);
extern char *SpawnExplosion(char *, int, int, int, int, int, int, int, float, float, int, int, int, int);

/* Retires the measured stage-46 record: clears the guard, drops the effect and re-tags the object. */
void enemy_reset_to_idle_pal(Moby *obj)
{
    JobaEnemy3Vars *state = obj->pvars;

    if (state->has_attack_turn == 1) {
        arena_give_back_attack_turn_l11(obj->parent, MOBY_CLASS_FLYING_ENEMY_2);
        state->target = 0;
    } else {
        state->target = 0;
    }
    state->has_attack_turn = 0;
    if (obj->in_view) {
        SpawnExplosion(obj->position, 0, 0, 0x1E, 5, 0, 0x32, 1, 0.3f, 0.0f, 0, 0, 0, 0);
        snd_play_from_class_bank(0, 0, obj, 0xDF7);
    }
    anim_start_blended(obj, 0, 0, 3);
    MobyAnimAdvance(obj);
    moby_set_state(obj, 1, 0);
    obj->in_view = 0;
    obj->collision = 0;
    obj->flags = (obj->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}
