#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"



typedef struct {
    float v[4];
} InputVector __attribute__((aligned(16)));

extern int g_pad_held_flags;
extern void moby_transform_joint_to_world(void *, int, void *);
extern void CalculateAimedLaunchVelocity(void *, void *, int, int, float, float, float, float);
extern int coll_trace_projectile_to_impact(void *, void *, void *, void *, void *, int, int, float);
extern int fast_dec_word_timer(void *);
extern int weapon_spend_ammo(int, int);
extern void start_equipped_item_animation(void);
extern int PlayMobySound(int, int, void *);
extern char *megaturret_spawn_shot(void *, void *, void *);
extern void cancel_hero_item_animation(void);
extern void ref_L00_003C8828_00(void (*)(void *), void *);
extern void owner_effect_draw_active(void *);

/* Per-frame update of the Megaturret Glove weapon (moby class 2661). It aims, waits for the fire button, then after a short delay launches the turret and cools down. */
void megaturret_glove_update(Moby *owner)
{
    InputVector origin, target;
    InputVector *targetVector;
    char *context = (owner->pvars);
    int allowed;
    float radius;

    moby_transform_joint_to_world(owner, 0, &origin);
    targetVector = &target;
    radius = g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON ? 11.0f : 4.5f;
    CalculateAimedLaunchVelocity(targetVector, &origin, 0, 0, 1.5f, radius, 0.25f, 0.0030555557f);
    allowed = 1;
    (*(int *)((char *)(context) + 0x24)) = coll_trace_projectile_to_impact(&origin, targetVector, context,
        context + 0x10, owner, 0, 0, 0.0030555557f);

    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown))
            allowed = 0;
    } else {
        g_hero.weapon_cooldown = 40;
    }

    switch ((owner->state)) {
    case 0:
        (owner->state) = 1;
        (*(int *)((char *)(context) + 0x24)) = 0;
        /* Fall through. */
    case 1:
        if ((g_pad_held_flags & g_hero.items[0].button_mask) && !g_hero.item_use_locked && allowed) {
            if (weapon_spend_ammo(-1, 1)) {
                start_equipped_item_animation();
                (owner->state) = 2;
                (*(int *)((char *)(context) + 0x20)) = 20;
            } else {
                PlayMobySound(2, 0, owner);
            }
        }
        break;
    case 2:
        if (fast_dec_word_timer(context + 0x20)) {
            PlayMobySound(0, 0, owner);
            megaturret_spawn_shot(owner, &origin, targetVector);
            cancel_hero_item_animation();
            (owner->state) = 3;
            (*(int *)((char *)(context) + 0x20)) = 10;
        }
        break;
    case 3:
        if (fast_dec_word_timer(context + 0x20))
            (owner->state) = 1;
        break;
    }
    ref_L00_003C8828_00(owner_effect_draw_active, owner);
}
