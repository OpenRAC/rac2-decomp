#include "common.h"
#include "structs/impact.h"
#include "game/moby.h"
#include "game/math.h"
/* Updates contact state, retaining the separate attached-owner pointer lifetime.
 * Position and fallback vectors are complete sixteen-byte transfers. */
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/yeedil_turret.h"
#include "structs/vector.h"

extern float g_turret_health_aim_scale __attribute__((sda));


extern int weapon_select_aim_target(char *, int, float, float, void *, int);

extern void turret_death_burst(char *);

/* Handles the turret's health and aim target: sets it up on the first frame, takes damage from hits, and blows up when its health reaches zero. */
void turret_update_health_aim(Moby *moby) {
    YeedilTurretVars *state;
    Impact *hit;
    Moby *hitter;
    short hit_class;
    float damage;

    state = moby->pvars;
    if (moby->state == 0) {
        moby_set_state(moby, 1, -1);
        moby->flags = (moby->flags | (MOBY_HIDDEN | MOBY_NO_ANIM)) & 0xEFFF;
        moby->collision = 0;
        qcopy(state->last_position, moby->position);
        moby->scale =
            moby->pclass->scale * g_turret_health_aim_scale;
        state->voice_index = -1;
    }
    if (moby->state == 1) {
        return;
    }
    hit = moby_get_hit(moby, 0x10000, 0);
    if (hit != 0) {
        hitter = hit->source;
        if ((unsigned int *)hitter != 0) {
            hit_class = hitter->oclass;
            if (hit_class == MOBY_CLASS_PROJECTILE_5 || hit_class == MOBY_CLASS_TARGETED_PROJECTILE_BURSTS) {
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
    weapon_select_aim_target(moby, state->aim_target, 1024.0f, 37.0f, 0, 0);
    if ((u32)state->aim.moby != 0) {
        return;
    }
    {
        Hero *base = ((u32 *)&g_hero);
        *(u32 *)&state->aim.moby = (u32)base->moby;
        qcopy(state->aim.position, ((char *)base->motion.near_ground_point));
    }
}
