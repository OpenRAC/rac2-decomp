#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/miniturret_glove.h"
#include "structs/pad.h"
#include "game/audio.h"
#include "game/math.h"
#include "game/hero.h"
#include "structs/throw_target.h"

/* miniturret_glove_update_l00_pal, the PAL copy of miniturret_glove_update_l00: the same C, where 0.25f becomes 0.3f,
   0.00305556f becomes 0.0044f, and the 50 Hz counts 40, 20 and 10 become 33, 17 and 8. */
extern void miniturret_glove_draw_pal();

extern void CalculateAimedLaunchVelocity(void *, void *, float, float, float, float, int, int);
extern int coll_trace_projectile_to_impact_pal(void *, void *, void *, void *, char *, int, int, float);
extern void start_equipped_item_animation_pal(void), cancel_hero_item_animation_pal(void), gfx_register_overlay_draw_callback(void *, char *);
extern char *miniturret_spawn_shot_pal(void *, void *);
/* Updates the Miniturret Glove: it aims, then shoots a miniturret after a short wind-up (PAL: 50 Hz counts). */
void miniturret_glove_update_l00_pal(Moby *self)
{
    char muzzlePos[16], aimPos[16];
    char *aimPosPtr;
    MiniturretGloveVars *vars = self->pvars;
    int ready;
    float reach;
    Moby *shot;
    moby_transform_joint_to_world(self, 0, muzzlePos);
    aimPosPtr = aimPos;
    reach = g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON ? 11.0f : 4.5f;
    CalculateAimedLaunchVelocity(aimPosPtr, muzzlePos, 1.5f, reach, 0.3f, 0.0044f, 0, 0);
    vars->has_hit = coll_trace_projectile_to_impact_pal(muzzlePos, aimPosPtr, vars, vars->normal, self, 0, 0, 0.0044f);
    ready = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer((int *)&g_hero.weapon_cooldown)) ready = 0;
    } else g_hero.weapon_cooldown = 33;
    switch (self->state) {
    case 0:
        self->state = 1;
        vars->has_hit = 0;
        /* Fall through. */
    case 1:
        if ((g_pad_state.pressed & g_hero.items[0].button_mask) &&
            !g_hero.item_use_locked && ready) {
            if (weapon_spend_ammo(-1, 1)) {
                start_equipped_item_animation_pal();
                self->state = 2;
                vars->timer = 17;
            } else PlayMobySound(2, 0, self);
        }
        break;
    case 2:
        if (fast_dec_word_timer(&vars->timer)) {
            PlayMobySound(0, 0, self);
            shot = miniturret_spawn_shot_pal(muzzlePos, aimPosPtr);
            shot->parent = self;
            cancel_hero_item_animation_pal();
            self->state = 3;
            vars->timer = 8;
        }
        break;
    case 3:
        if (fast_dec_word_timer(&vars->timer)) self->state = 1;
        break;
    }
    gfx_register_overlay_draw_callback(miniturret_glove_draw_pal, self);
}

extern void part_draw_spinning_billboard_pair_pal(float scale, ThrowTarget *target,
                                    float *vector, int mode);

void miniturret_glove_draw_pal(Moby *owner)
{
    ThrowTarget *target = owner->pvars;
    if (target->will_hit) {
        part_draw_spinning_billboard_pair_pal(1.0f, target, target->normal, 0);
    }
}
