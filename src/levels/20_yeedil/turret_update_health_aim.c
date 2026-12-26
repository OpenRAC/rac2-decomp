#include "names.h"
/* Updates contact state, retaining the separate attached-owner pointer lifetime.
 * Position and fallback vectors are complete sixteen-byte transfers. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/yeedil_turret.h"
#include "structs/vector.h"


extern float g_turret_health_aim_scale __attribute__((sda));


extern void moby_set_state(char *, int, int);

extern void *moby_get_hit(char *, int, int);

extern float moby_update_aim_target_strength(char *, char *);

extern int weapon_select_aim_target(char *, int, void *, int, float, float);
extern float ApproachValue(float *, float, float);

extern void turret_death_burst(char *);

/* Handles the turret's health and aim target: sets it up on the first frame, takes damage from hits, and blows up when its health reaches zero. */
void turret_update_health_aim(Moby *moby) {
    YeedilTurretVars *state;
    char *hit;
    u32 *hitter;
    short hit_class;
    float damage;

    state = moby->pvars;
    if (moby->state == 0) {
        moby_set_state(moby, 1, -1);
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby->collision = 0;
        qcopy(state->unk_180, moby->position);
        moby->scale =
            *(float *)((u32)((u8 *)moby->pclass) + 0x24) * g_turret_health_aim_scale;
        state->voice_index = -1;
    }
    if (moby->state == 1) {
        return;
    }
    hit = moby_get_hit(moby, 0x10000, 0);
    if (hit != 0) {
        hitter = *(u32 **)(hit + 0x20);
        if (hitter != 0) {
            hit_class = *(short *)((char *)hitter + 0xAA);
            if (hit_class == 0x12F2 /* moby class 4850 */ || hit_class == 0x12EF /* moby class 4847 */) {
                hit = 0;
            }
        }
    }
    damage = moby_update_aim_target_strength(moby, hit);
    ApproachValue(&state->info.health, 0.0f, damage);
    moby->hit_slot = MOBY_NO_HIT;
    if (state->info.health == 0.0f) {
        turret_death_burst(moby);
        moby->hit_slot = MOBY_NO_HIT;
        moby_set_state(moby, 1, -1);
        moby->collision = 0;
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
    }
    if (moby->state == 5) {
        return;
    }
    {
    char *owner = state->selected;
    if (owner != 0) {
        *(u32 *)&state->aim.moby = (u32)owner;
        qcopy(state->aim.position, (owner + 0x10));
        state->aim.position[2] = state->aim.position[2] + 0.5f;
        return;
    }
    }
    weapon_select_aim_target(moby, state->unk_160, 0, 0, 1024.0f, 37.0f);
    if ((u32)state->aim.moby != 0) {
        return;
    }
    {
        u32 *base = (u32 *)((u32 *)&g_hero);
        *(u32 *)&state->aim.moby = base[0x8A4];
        qcopy(state->aim.position, ((char *)base + 0xD0));
    }
}
