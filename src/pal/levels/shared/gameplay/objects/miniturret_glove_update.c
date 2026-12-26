#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/miniturret_glove.h"
#include "structs/pad.h"

/* func_PAL_L00_003EED30, the PAL copy of func_L00_003EAA58: the same C, where 0.25f becomes 0.3f,
   0.00305556f becomes 0.0044f, and the 50 Hz counts 40, 20 and 10 become 33, 17 and 8. */
extern void miniturret_glove_draw_pal();

extern PadState g_pad_state;
extern void CalculateAimedLaunchVelocity(void *, void *, float, float, float, float, int, int);
extern int coll_trace_projectile_to_impact_pal(void *, void *, void *, void *, char *, int, int, float);
extern int fast_dec_word_timer(void *), weapon_spend_ammo(int, int);
extern void start_equipped_item_animation_pal(void), cancel_hero_item_animation_pal(void), ref_L00_003EAA58_00(void *, char *);
extern int PlayMobySound(int, int, char *);
extern char *miniturret_spawn_shot_pal(void *, void *);
/* Updates the Miniturret Glove: it aims, then shoots a miniturret after a short wind-up (PAL: 50 Hz counts). */
void miniturret_l00_glove_update_pal(Moby *self)
{
    char muzzle[16], aim_buf[16];
    char *aim;
    MiniturretGloveVars *vars = self->pvars;
    int ready;
    float scale;
    char *shot;
    moby_transform_joint_to_world(self, 0, muzzle);
    aim = aim_buf;
    scale = g_hero.state.current == HERO_STATE_LOOK_WITH_WEAPON ? 11.0f : 4.5f;
    CalculateAimedLaunchVelocity(aim, muzzle, 1.5f, scale, 0.3f, 0.0044f, 0, 0);
    vars->has_hit = coll_trace_projectile_to_impact_pal(muzzle, aim, vars, vars->normal, self, 0, 0, 0.0044f);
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
            shot = miniturret_spawn_shot_pal(muzzle, aim);
            *(char **)(shot + 0xB8) = self;
            cancel_hero_item_animation_pal();
            self->state = 3;
            vars->timer = 8;
        }
        break;
    case 3:
        if (fast_dec_word_timer(&vars->timer)) self->state = 1;
        break;
    }
    ref_L00_003EAA58_00(miniturret_glove_draw_pal, self);
}

typedef struct AnalysisOwner {
    unsigned char prefix_00[0x68];
    void *context_68;
} AnalysisOwner;
typedef struct AnalysisConditionalContext {
    unsigned char prefix_00[0x10];
    float vector_10[4];
    unsigned int field_20;
    unsigned int active_24;
} AnalysisConditionalContext;
extern void func_002FDBD8_4(float scale, AnalysisConditionalContext *context,
                                    float *vector, int mode);

/* When the context flag at offset 0x24 is nonzero, pass scale 1.0, the context, its vector at offset 0x10 and mode zero to the bound helper; original game role is unknown. */
void miniturret_glove_draw_pal(AnalysisOwner *owner)
{
    AnalysisConditionalContext *context = owner->context_68;
    if (context->active_24 != 0) {
        func_002FDBD8_4(1.0f, context, context->vector_10, 0);
    }
}

