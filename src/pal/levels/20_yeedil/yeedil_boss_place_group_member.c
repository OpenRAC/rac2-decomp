#include "common.h"
#include "game/moby.h"
#include "game/math.h"

#include "structs/moby.h"
#include "pvars/yeedil_boss.h"
#include "structs/vector.h"
extern u16 *g_moby_group_lists_l20[];
extern Moby *g_moby_pool_start_l20;
extern int g_moby_group_count_l20 __attribute__((sda));
extern char *glow_effect_create(char *, char *, int, int);

/* Takes the first usable object of the enemy group, moves it to the given place and starts it with a small effect. Returns that object. (PAL) */
char *yeedil_boss_place_group_member_pal(Moby *moby, VecQuad *position) {
    YeedilBossVars *state = moby->pvars;
    u16 *rec;
    Moby *found = 0;
    Vec4 buf;

    for (rec = g_moby_group_lists_l20[state->wave_group];
         (state->wave_group & 0xFF) != 0xFF && state->wave_group <= g_moby_group_count_l20 && rec != 0 &&
         ((rec != 0 && (s16)rec[-1] >= 0) || rec == g_moby_group_lists_l20[state->wave_group]);
         rec++) {
        Moby *e = &g_moby_pool_start_l20[*rec & 0x7FFF];

        if ((char *)e != 0 && moby_is_state_six(e) != 0)
            found = e;
        break;
    }
    if (found != 0) {
        char *p = found->position;
        char *found_vars;

        qcopy(p, position);
        nanotech_crate_init(found);
        moby_fuse_linked_objects(found, p, found->rot, 0, 0);
        found_vars = found->pvars;
        *(int *)(found_vars + 0xAC) |= 8;
        qcopy(&buf, p);
        buf.f[2] -= 0.5f;
        glow_effect_create(found, &buf, 0x12C, 0);
    }
    return found;
}
