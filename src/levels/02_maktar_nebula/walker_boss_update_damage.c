#include "common.h"
#include "structs/moby.h"
#include "pvars/brawler_legs.h"

extern int g_moby_l02_pool[] __attribute__((sda));
/* Read-only view: these loads may pass the state stores, as in retail. */
extern const int D_L02_001B359C_1[] __attribute__((sda));
extern int g_boss_damage_totals[];
extern int FloatToInt(float);
extern void get_moby_color(char *, void *, void *, void *);
extern void FastMemSet(void *, int, int);
extern void brawler_switch_off_actor(char *);
extern void *moby_get_hit(char *, int, int);
extern float moby_update_aim_target_strength(char *, void *);
extern void gfx_start_color_fade(int, char *);
extern void moby_set_state(char *, int, int);
extern void moby_copy_joint_transform_to_object(char *, char *, int, int);
extern int weapon_select_aim_target(char *, int, int, int, float, float);
extern void chainblade_advance_health_phase(char *);
extern void arena_set_current_boss(void *, void *);
extern void walker_boss_update_movement_shake(char *);
extern void twin_muzzle_turret_update(char *);

/* Field-at-use prefix only; the full state allocation is not inferred. */
typedef struct InitPrefix {
    u8 reserved00[0x28]; u8 mode, ready; u8 reserved2A[6];
    float radius; u8 reserved34[0x14]; u8 flag; u8 reserved49; u8 limit;
    u8 reserved4B[5]; int enabled; float gain, weight, scale, turn;
    u8 reserved64[0x18]; float rate, maximum, epsilon; int phase;
    u8 reserved8C[0x98]; float blend; u8 reserved128[0x11]; u8 active;
} InitPrefix;

/* Sets up a Maktar walker boss on its first frame, then handles damage taken, its health, and hit reactions every frame. */
void walker_boss_update_damage(Moby *moby) {
    BrawlerLegsVars *vars = moby->pvars;
    char *owner_moby;
    Moby *body_part;
    char *legs_moby;
    char *legs_moby2;
    char *hit_info;
    char *hit_source;
    float damage_amount;
    if (moby->state == 0) {
        InitPrefix *init_vars = (InitPrefix *)vars;
        init_vars->flag = FloatToInt(15.0f);
        init_vars->limit = FloatToInt(24.0f);
        init_vars->active = 1;
        init_vars->mode = 3;
        init_vars->blend = 0.5f;
        init_vars->gain = 1.0f;
        init_vars->weight = 1.0f;
        init_vars->scale = 1.0f;
        init_vars->phase = 2;
        init_vars->turn = 1.1344641f;
        init_vars->maximum = 0.52359885f;
        init_vars->epsilon = 0.01f;
        init_vars->rate = 0.013888889f;
        init_vars->radius = 11.0f;
        init_vars->ready = 0;
        init_vars->enabled = 0;
        owner_moby = (char *)((((BrawlerLegsVars *)moby->pvars)->body << 8) + D_L02_001B359C_1[0]);
        *(unsigned short *)(owner_moby + 0x34) |= 6;
        vars->delay = 60;
        get_moby_color(moby, &vars->color, &vars->color_2, &vars->color_3);
        FastMemSet(&vars->part_170, 0, 0x40);
        FastMemSet(&vars->part_1B0, 0, 0x40);
        brawler_switch_off_actor(moby);
        *(char **)((((BrawlerLegsVars *)moby->pvars)->body << 8) + g_moby_l02_pool[0] + 0xB8) = moby;
        vars->glow_color = 0x40FF00EA;
        vars->glow_color_3 = 0x40FF00EA;
        *(int *)&vars->hit_source = 0;
        vars->is_hurt = 0;
        vars->glow_color_2 = 0x40FF00EA;
        vars->phase = 0;
        return;
    }
    hit_info = moby_get_hit(moby, 0x10000, 0);
    damage_amount = moby_update_aim_target_strength(moby, hit_info);
    if (hit_info && *(char **)(hit_info + 0x20)) {
        hit_source = *(char **)(hit_info + 0x20);
        if (*(short *)(hit_source + 0xAA) == 0xC89 /* moby class 3209 */ || *(short *)(hit_source + 0xAA) == 0xBFE /* moby class 3070 */)
            damage_amount *= 0.35f;
    }
    if (damage_amount > 0.0f) {
        if (moby->state >= 5 && moby->state != 10 &&
            moby->state != 11) {
            vars->info.health -= damage_amount;
            { int at = vars->info.hit_kind * 4 + 0xE0; *(int *)((char *)g_boss_damage_totals + at) += (int)(damage_amount * 32.0f); }
            if (vars->flash == 0)
                gfx_start_color_fade((int)moby, &vars->flash);
            if (damage_amount > 3.0f && moby->state == 6 && moby->seq == 7) {
                vars->previous_state = moby->state;
                legs_moby2 = (char *)((((BrawlerLegsVars *)moby->pvars)->body << 8) + D_L02_001B359C_1[0]);
                vars->unk_28C =
                    *(unsigned char *)(legs_moby2 + 0x43) != 255 ? *(unsigned char *)(legs_moby2 + 0x43)
                                                               : *(unsigned char *)(legs_moby2 + 0x42);
                vars->previous_behavior = moby->command;
                moby_set_state(moby, 9, -1);
                vars->turn_limit = 0.1939255f;
            }
            if (vars->info.health <= 0.0f) {
                vars->turn_limit = 0.387851f;
                moby_set_state(moby, 10, -1);
            }
        }
    }
    moby->hit_slot = MOBY_NO_HIT;
    *(unsigned char *)((((BrawlerLegsVars *)moby->pvars)->body << 8) + g_moby_l02_pool[0] + 0xA8) = 255;
    legs_moby = (char *)(g_moby_l02_pool[0] + (((BrawlerLegsVars *)moby->pvars)->body << 8));
    if (legs_moby && (char *)((BrawlerLegsVars *)moby->pvars)->top)
        moby_copy_joint_transform_to_object(legs_moby, (char *)((BrawlerLegsVars *)moby->pvars)->top, 4, 0);
    vars->sees_target = weapon_select_aim_target(moby, vars->aim_target, 0, 0, 100.0f, 100.0f);
    body_part = (void *)vars->aim.moby;
    *(void **)&vars->body_part = body_part;
    if (moby->state != 3)
        qcopy(vars->target_position, body_part->position);
    if (vars->info.morph == 2) {
        hit_source = vars->hit_source;
        if (hit_source && *(unsigned char *)(hit_source + 0x20) != 254 && *(unsigned char *)(hit_source + 0x20) != 253 &&
            *(unsigned char *)(hit_source + 0x20) >= 3) {
            chainblade_advance_health_phase(vars->hit_source);
            arena_set_current_boss(moby->parent, vars->hit_source);
        }
        brawler_switch_off_actor(moby);
    }
    walker_boss_update_movement_shake(moby);
    twin_muzzle_turret_update(moby);
}
