#include "common.h"
#include "pal_units.h"
#include "structs/impact.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/math.h"
/* walker_boss_update_damage_pal, the PAL copy of walker_boss_update_damage: the same C, where rename moby_update_aim_target_strength becomes moby_update_aim_target_strength_pal; rename gfx_start_color_fade becomes gfx_start_color_fade_pal; rename walker_boss_update_movement_shake becomes walker_boss_update_movement_shake_pal; rename twin_muzzle_turret_update becomes twin_muzzle_turret_update_pal. */
#include "structs/moby.h"
#include "pvars/brawler_legs.h"

extern int g_moby_l02_pool[] __attribute__((sda));
/* Read-only view: these loads may pass the state stores, as in retail. */
extern const int D_L02_001B359C_1[] __attribute__((sda));
extern int g_boss_damage_totals[];
extern void brawler_switch_off_actor(char *);
extern float moby_update_aim_target_strength_pal(char *, void *);
extern void gfx_start_color_fade_pal(int, char *);
extern int weapon_select_aim_target(char *, int, int, int, float, float);
extern void chainblade_advance_health_phase(char *);
extern void arena_set_current_boss(void *, void *);
extern void walker_boss_update_movement_shake_pal(char *);
extern void twin_muzzle_turret_update_pal(char *);

/* Field-at-use prefix only; the full state allocation is not inferred. */
typedef struct InitPrefix {
    u8 reserved00[0x28]; u8 mode, ready; u8 reserved2A[6];
    float radius; u8 reserved34[0x14]; u8 flag; u8 reserved49; u8 limit;
    u8 reserved4B[5]; int enabled; float gain, weight, scale, turn;
    u8 reserved64[0x18]; float rate, maximum, epsilon; int phase;
    u8 reserved8C[0x98]; float blend; u8 reserved128[0x11]; u8 active;
} InitPrefix;

/* Sets up a Maktar walker boss on its first frame, then handles damage taken, its health, and hit reactions every frame. */
void walker_boss_update_damage_pal(Moby *self) {
    BrawlerLegsVars *state = self->pvars;
    BrawlerLegsVars *entry;
    char *part;
    char *owner;
    BrawlerLegsVars *attacker;
    Impact *damage;
    Moby *source;
    float amount;
    if (self->state == 0) {
        InitPrefix *initial = (InitPrefix *)state;
        initial->flag = FloatToInt(15.0f);
        initial->limit = FloatToInt(24.0f);
        initial->active = 1;
        initial->mode = 3;
        initial->blend = 0.5f;
        initial->gain = 1.0f;
        initial->weight = 1.0f;
        initial->scale = 1.0f;
        initial->phase = 2;
        initial->turn = DEG(65);
        initial->maximum = DEG(30);
        initial->epsilon = 0.01f;
        initial->rate = PAL_ACCEL(PER_SEC_SQ(50));
        initial->radius = 11.0f;
        initial->ready = 0;
        initial->enabled = 0;
        entry = (char *)((((BrawlerLegsVars *)self->pvars)->body << 8) + D_L02_001B359C_1[0]);
        *(unsigned short *)(&entry->info.damage) |= 6;
        state->delay = 50;
        get_moby_color(self, &state->color, &state->color_2, &state->color_3);
        FastMemSet(&state->part_170, 0, 0x40);
        FastMemSet(&state->part_1B0, 0, 0x40);
        brawler_switch_off_actor(self);
        *(char **)((((BrawlerLegsVars *)self->pvars)->body << 8) + g_moby_l02_pool[0] + 0xB8) = self;
        state->glow_color = 0x40FF00EA;
        state->glow_color_3 = 0x40FF00EA;
        state->hit_source = 0;
        state->is_hurt = 0;
        state->glow_color_2 = 0x40FF00EA;
        state->phase = 0;
        return;
    }
    damage = moby_get_hit(self, 0x10000, 0);
    amount = moby_update_aim_target_strength_pal(self, damage);
    if (damage && damage->source) {
        source = damage->source;
        if (source->oclass == 0xC89 || source->oclass == 0xBFE)
            amount *= 0.35f;
    }
    if (amount > 0.0f) {
        if (self->state >= 5 && self->state != 10 &&
            self->state != 11) {
            state->info.health -= amount;
            { int at = state->info.hit_kind * 4 + 0xE0; *(int *)((char *)g_boss_damage_totals + at) += (int)(amount * 32.0f); }
            if (state->flash == 0)
                gfx_start_color_fade_pal((int)self, &state->flash);
            if (amount > 3.0f && self->state == 6 && self->seq == 7) {
                state->previous_state = self->state;
                attacker = (char *)((((BrawlerLegsVars *)self->pvars)->body << 8) + D_L02_001B359C_1[0]);
                state->saved_anim =
                    attacker->info.unk_20[3] != 255 ? attacker->info.unk_20[3]
                                                               : attacker->info.unk_20[2];
                state->previous_behavior = self->command;
                moby_set_state(self, 9, -1);
                state->turn_limit = PAL_ACCEL(0.1939255f);
            }
            if (state->info.health <= 0.0f) {
                state->turn_limit = PAL_ACCEL(0.387851f);
                moby_set_state(self, 10, -1);
            }
        }
    }
    self->hit_slot = MOBY_NO_HIT;
    *(unsigned char *)((((BrawlerLegsVars *)self->pvars)->body << 8) + g_moby_l02_pool[0] + 0xA8) = 255;
    owner = (char *)(g_moby_l02_pool[0] + (((BrawlerLegsVars *)self->pvars)->body << 8));
    if (owner && (char *)((BrawlerLegsVars *)self->pvars)->top)
        moby_copy_joint_transform_to_object(owner, (char *)((BrawlerLegsVars *)self->pvars)->top, 4, 0);
    state->sees_target = weapon_select_aim_target(self, state->aim_target, 0, 0, 100.0f, 100.0f);
    part = (void *)state->aim.moby;
    *(void **)&state->body_part = part;
    if (self->state != 3)
        qcopy(state->target_position, part + 0x10);
    if (state->info.morph == 2) {
        source = state->hit_source;
        if (source && source->state != MOBY_FREE && source->state != MOBY_DELETED &&
            source->state >= 3) {
            chainblade_advance_health_phase(state->hit_source);
            arena_set_current_boss(self->parent, state->hit_source);
        }
        brawler_switch_off_actor(self);
    }
    walker_boss_update_movement_shake_pal(self);
    twin_muzzle_turret_update_pal(self);
}
