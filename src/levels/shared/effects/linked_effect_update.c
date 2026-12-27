#include "common.h"
#include "pvars/ranged_enemy.h"
#include "structs/moby.h"
#include "game/moby.h"
#include "game/math.h"




/* Keep the linked effect moby alive while the timer runs; delete both when it ends. */
void linked_effect_update(Moby *m)
{
    RangedEnemyVars *v = m->pvars;

    if (v->path_timer == 0) {
        if (v->attached_moby != 0 && ((u16)v->attached_moby->oclass == 0xA20 /* moby class 2592 */ || (u16)v->attached_moby->oclass == 0xA21 /* moby class 2593 */)) DeleteMoby(v->attached_moby);
        DeleteMoby(m);
        return;
    }
    fast_dec_word_timer(&v->path_timer);
    if (v->attached_moby != 0 && !((u16)v->attached_moby->oclass == 0xA20 /* moby class 2592 */ || (u16)v->attached_moby->oclass == 0xA21 /* moby class 2593 */)) {
        if (v->unk_310 == 0) v->attached_moby = CreateMoby(0xA20 /* moby class 2592 */);
        else v->attached_moby = CreateMoby(0xA21 /* moby class 2593 */);
        if (v->attached_moby == 0) {
            DeleteMoby(m);
            return;
        }
        moby_init_child_from_parent(v->attached_moby, m);
        v->attached_moby->flags |= 0x100;
    }
    v->attached_moby->flags |= 0x41;
    v->attached_moby->flags &= 0xEFFF;
    v->attached_moby->collision = 0;
    qcopy(m->position, v->target);
    m->rot[0] = m->rot[1] = 0.0f;
    v->info.health = v->info.max_health;
    m->collision = 0;
    m->flags = (m->flags | 0x41) & 0xEFFF;
    v->reaction.flags = 0;
    v->info.morph = 1;
    moby_set_state(m, 0x17, BRUTE_ARRIVES);
}
