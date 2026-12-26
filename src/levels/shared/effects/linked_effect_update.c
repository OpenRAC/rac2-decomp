#include "common.h"
#include "structs/moby.h"


typedef struct Vars {
    u8 pad000[0x20];
    f32 f20;
    s16 h24;
    u8 pad026[0x2E - 0x26];
    u8 b2E;
    u8 pad02F[0x88 - 0x2F];
    s16 h88;
    u8 pad08A[0x310 - 0x8A];
    s16 h310;
    u8 pad312[0x338 - 0x312];
    s32 timer;
    u8 pad33C[0x340 - 0x33C];
    f32 home[4];
    u8 pad350[0x370 - 0x350];
    Moby *link;
} Vars;

extern int fast_dec_word_timer(void *);
extern Moby *CreateMoby(int);
extern void DeleteMoby(void *);
extern void moby_set_state(void *, int, int);
extern void moby_init_child_from_parent(void *, void *);

/* Keep the linked effect moby alive while the timer runs; delete both when it ends. */
void linked_effect_update(Moby *m)
{
    Vars *v = m->pvars;

    if (v->timer == 0) {
        if (v->link != 0 && ((u16)v->link->oclass == 0xA20 /* moby class 2592 */ || (u16)v->link->oclass == 0xA21 /* moby class 2593 */)) DeleteMoby(v->link);
        DeleteMoby(m);
        return;
    }
    fast_dec_word_timer(&v->timer);
    if (v->link != 0 && !((u16)v->link->oclass == 0xA20 /* moby class 2592 */ || (u16)v->link->oclass == 0xA21 /* moby class 2593 */)) {
        if (v->h310 == 0) v->link = CreateMoby(0xA20 /* moby class 2592 */);
        else v->link = CreateMoby(0xA21 /* moby class 2593 */);
        if (v->link == 0) {
            DeleteMoby(m);
            return;
        }
        moby_init_child_from_parent(v->link, m);
        v->link->flags |= 0x100;
    }
    v->link->flags |= 0x41;
    v->link->flags &= 0xEFFF;
    v->link->collision = 0;
    qcopy(m->position, v->home);
    m->rot[0] = m->rot[1] = 0.0f;
    v->f20 = v->h24;
    m->collision = 0;
    m->flags = (m->flags | 0x41) & 0xEFFF;
    v->h88 = 0;
    v->b2E = 1;
    moby_set_state(m, 0x17, 4);
}
