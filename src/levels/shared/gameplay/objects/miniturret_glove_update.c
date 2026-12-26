#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/miniturret_glove.h"
#include "structs/pad.h"

extern void miniturret_glove_draw(char *);

extern PadState g_pad_state;
extern void CalculateAimedLaunchVelocity(void *, void *, float, float, float, float, int, int);
extern int coll_trace_projectile_to_impact(void *, void *, void *, void *, char *, int, int, float);
extern int fast_dec_word_timer(void *), weapon_spend_ammo(int, int);
extern void start_equipped_item_animation(void), cancel_hero_item_animation(void), ref_L00_003EAA58_00(void *, char *);
extern int PlayMobySound(int, int, char *);
extern char *miniturret_spawn_shot(void *, void *);
/* Updates the Miniturret Glove: it aims, then shoots a miniturret after a short wind-up. */
void miniturret_l00_glove_update(Moby *self)
{
    char muzzlePos[16], aimPos[16];
    char *aimPosPtr;
    MiniturretGloveVars *vars = self->pvars;
    int ready;
    float reach;
    char *shot;
    moby_transform_joint_to_world(self, 0, muzzlePos);
    aimPosPtr = aimPos;
    reach  =  g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON ? 11.0f : 4.5f;
    CalculateAimedLaunchVelocity(aimPosPtr, muzzlePos, 1.5f, reach, 0.25f, 0.003055555745959282f, 0, 0);
    vars->has_hit = coll_trace_projectile_to_impact(muzzlePos, aimPosPtr, vars, vars->normal, self, 0, 0, 0.003055555745959282f);
    ready = 1;
    if (g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON) {
        if (!fast_dec_word_timer(&g_hero.weapon_cooldown)) ready = 0;
    } else g_hero.weapon_cooldown = 40;
    switch (self->state) {
    case 0:
        self->state = 1;
        vars->has_hit = 0;
        /* Fall through. */
    case 1:
        if ((g_pad_state.pressed &g_hero.items[0].button_mask) &&
            !g_hero.item_use_locked && ready) {
            if (weapon_spend_ammo(-1, 1)) {
                start_equipped_item_animation();
                self->state = 2;
                vars->timer = 20;
            } else PlayMobySound(2, 0, self);
        }
        break;
    case 2:
        if (fast_dec_word_timer(&vars->timer)) {
            PlayMobySound(0, 0, self);
            shot = miniturret_spawn_shot(muzzlePos, aimPosPtr);
            *(char **)(shot + 0xB8) = self;
            cancel_hero_item_animation();
            self->state = 3;
            vars->timer = 10;
        }
        break;
    case 3:
        if (fast_dec_word_timer(&vars->timer)) self->state = 1;
        break;
    }
    ref_L00_003EAA58_00(miniturret_glove_draw, self);
}
