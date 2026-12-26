#include "common.h"
#include "pvars/joba_enemy3.h"
#include "structs/moby.h"

extern void anim_start_blended(void *, int, int, int);
extern void moby_set_state(void *, int, int);
extern void func_002A05A8(char *);
extern void arena_add_waiting_fighter(unsigned char *object, int class_id);
extern char *SpawnExplosion(char *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern int snd_play_from_class_bank(int, int, void *, int);
extern void anim_start_blended(void *, int, int, int);
extern void func_002A05A8(char *);
extern void moby_set_state(void *, int, int);

/* Retires the measured stage-46 record: clears the guard, drops the effect and re-tags the object. */
void enemy_reset_to_idle_pal(Moby *obj)
{
    JobaEnemy3Vars *state = obj->pvars;

    if (state->unk_282 == 1) {
        arena_add_waiting_fighter(obj->parent, 0xD37);
        state->unk_270 = 0;
    } else {
        state->unk_270 = 0;
    }
    state->unk_282 = 0;
    if (obj->in_view) {
        SpawnExplosion(obj->position, 0, 0, 0x1E, 5, 0, 0x32, 1, 0.3f, 0.0f, 0, 0, 0, 0);
        snd_play_from_class_bank(0, 0, obj, 0xDF7);
    }
    anim_start_blended(obj, 0, 0, 3);
    func_002A05A8(obj);
    moby_set_state(obj, 1, 0);
    obj->in_view = 0;
    obj->collision = 0;
    obj->flags = (obj->flags & ~MOBY_IS_TARGET) | MOBY_HIDDEN | MOBY_NO_UPDATE | MOBY_NO_BOUNDS | MOBY_NO_ANIM;
}

