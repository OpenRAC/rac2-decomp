/* crate_update_pal, the PAL copy of CrateUpdate: the same C, where rename UpdateCrateStackMotion becomes UpdateCrateStackMotion_pal; rename DestroyCrate becomes DestroyCrate_pal; rename crate_drop_loot becomes crate_drop_loot_pal; wrap math_random_float_range(5.0f, 15.0f) (({e}) * 5.0f + 2.0f) * 0.16; wrap math_random_float_range(5.0f, 15.0f) (({e}) * 5.0f + 2.0f) * 0.16. */
#include "common.h"
#include "structs/impact.h"
#include "moby_classes.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/audio.h"

/* crate_update_pal: per-frame update of a crate, after RAC1's crate_update
 * (OpenRAC/rac1-decomp, src/overlays/shared/morphoray_chicken_and_drones.c, GPL-3.0).
 * States: 0 initialize, 1 process hits, 2 class-change cooldown, 3 broken, 4 reactivation delay,
 * 5 detonation countdown, 6 wait to respawn. */

/* The hit message moby_get_hit returns. */
typedef struct {
    char pad00[0x24];
    int flags;                  /* 0x24: 0x1000000 a touch, 0x20000 detonates at once */
    char pad28[4];
    float f2C;                  /* 0x2C */
} CrateHit;

typedef struct {
    char pad00[0x1E];
    unsigned short flags;       /* 0x1E */
} CrateColl;

/* A crate's instance data. */
typedef struct {
    char pad00[0x20];
    CrateColl coll;             /* 0x20 */
    char pad40[0x90 - 0x40];
    float f90[4];               /* 0x90 */
    Moby *above;           /* 0xA0: the crate stacked on this one */
    Moby *below;           /* 0xA4: the crate this one stands on */
    int fA8;                    /* 0xA8 */
    int flags;                  /* 0xAC: 0xC runs the stack motion, clear bit 0 attaches to the ground */
    char padB0[4];
    int frame;                  /* 0xB4: g_level_frame_count when last updated */
    long long savedColor;       /* 0xB8 */
    char padC0[6];
    short fC6;                  /* 0xC6 */
    unsigned char respawns;     /* 0xC8 */
    unsigned char respawnTimer; /* 0xC9: 255 for never */
    unsigned char burstFrame;   /* 0xCA */
    char padCB;
    int fCC;                    /* 0xCC */
    char padD0[0xFC - 0xD0];
    void *linked;               /* 0xFC */
    int f100;                   /* 0x100 */
} CrateVars;

typedef struct {
    float position[4];          /* 0x00 */
    Moby *moby;            /* 0x10 */
    int f14;                    /* 0x14 */
    char pad18[4];
    float f1C;                  /* 0x1C */
    int f20;                    /* 0x20 */
    char pad24[0xC];
} __attribute__((aligned(16))) CrateBurst;

extern int g_level_frame_count MACRO_ADDR;   /* the frame counter */
extern char g_nearby_mobys[];

extern void UpdateCrateStackMotion_pal(Moby *);
extern void GroundAttachedUpdate(Moby *);
extern void *moby_spawn_linked_child(Moby *, int);
extern void DestroyCrate_pal(Moby *, int, CrateHit *);
extern void crate_drop_loot_pal(Moby *);
extern int coll_process_hit(void *, int, Moby *, void *, float);

void crate_update_pal(Moby *moby)
{
    CrateBurst burst;
    float position[4] __attribute__((aligned(16)));
    Moby *found;
    CrateVars *vars = moby->pvars;
    Impact *hit;
    int touched;
    CrateColl *coll = &vars->coll;

    if (vars->flags & 0xC) {
        if (vars->frame != g_level_frame_count) {
            UpdateCrateStackMotion_pal(moby);
        }
    }
    if (vars->above == 0) {
        coll->flags |= 1;
    }
    hit = moby_get_hit(moby, 0x5830001, 0);
    touched = 0;
    if (hit != 0 && hit->flags == 0x1000000) {
        hit = 0;
        touched = 1;
    }
    switch (moby->state) {
    case 0:
        if (vars->above != 0 && !moby_is_in_special_class_range(vars->above)) {
            vars->above = 0;
        }
        if (vars->below != 0 && !moby_is_in_special_class_range(vars->below)) {
            vars->below = 0;
        }
        vec_clear_128(vars->f90);
        moby->state = 1;
        vars->fA8 = 0;
        if (moby->oclass == MOBY_CLASS_AMMO_CRATE) {
            vars->frame++;
        }
        if (vars->fCC == 0) {
            vars->flags |= 0x14;
            if ((vars->flags ^ 1) & 1) {
                GroundAttachedUpdate(moby);
            }
        }
        vars->linked = 0;
        if (moby->oclass == MOBY_CLASS_AMMO_CRATE) {
            vars->fC6 = 100;
        } else if (moby->oclass == MOBY_CLASS_NANOTECH_CRATE) {
            vars->linked = moby_spawn_linked_child(moby, 0);
        } else if (moby->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE) {
            vars->linked = moby_spawn_linked_child(moby, 1);
        }
        break;
    case 1:
        if (moby_enters_state(moby)) {
            vars->f100 = 0;
        }
        if (moby->oclass == MOBY_CLASS_EXPLOSIVE_CRATE &&
            (g_hero.moby_ahead == moby || g_hero.coll_hit_moby == moby ||
             (g_hero.ground_moby == moby && g_hero.air_frames == 0) ||
             g_hero.ledge_moby == moby || touched)) {
            if (g_hero.state.control_mode == HERO_MODE_GRIND) {
                DestroyCrate_pal(moby, 1, 0);
                crate_drop_loot_pal(moby);
                break;
            }
            moby->command = 0;
            moby->state = 5;
            break;
        }
        if (hit != 0 && hit->damage > 0.0f) {
            int do_hit = 1;

            if (moby->oclass == MOBY_CLASS_METAL_CRATE && !(hit->flags & 0x20000)) {
                do_hit = 0;
            }
            if (moby->oclass == MOBY_CLASS_EXPLOSIVE_CRATE) {
                moby->state = 5;
                if (hit->flags & 0x20000) {
                    moby->command = 1;
                } else {
                    moby->command = FloatToInt(((math_random_float_range(5.0f, 15.0f)) * 5.0f + 2.0f) * 0.16666667f);
                }
                vars->savedColor = (long long)moby->light;
                do_hit = 0;
            }
            if (do_hit) {
                DestroyCrate_pal(moby, moby->oclass == MOBY_CLASS_EXPLOSIVE_CRATE, (CrateHit *)hit);
                crate_drop_loot_pal(moby);
            }
            moby->hit_slot = 255;
        }
        break;
    case 2:
        if (--moby->command == 255) {
            moby->hit_slot = 255;
            moby->state = 1;
        }
        break;
    case 3:
        if (moby->oclass == MOBY_CLASS_EXPLOSIVE_CRATE && vars->burstFrame < 18) {
            float radius;
            int target;

            burst.moby = moby;
            burst.f1C = 2.0f;
            qcopy(&burst, moby->rot_rows[0]);
            burst.f20 = 0;
            vec_scale_to_length(position, moby->rot_rows[2], 0.5f);
            FastVecAdd(position, position, moby->position);
            radius = IntToFloat(vars->burstFrame) * 0.05882353f;
            burst.f14 = 1;
            coll_process_hit(position, 16, moby, &burst, radius + radius);
            burst.f14 = 0x30000;
            target = coll_process_hit(position, 16, g_hero.moby, 0, radius * 3.0f);
            if (target != 0) {
                moby_queue_knockback_for_nodes(moby, position, g_nearby_mobys, target, g_hero.moby, 0x10000, 0, 0x30000, 4.0f, 1.0f, 1.0f);
            }
            vars->burstFrame++;
        } else if (vars->respawns != 0) {
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            moby->collision = 0;
            if (moby->bolts >= 2) {
                moby->bolts = 1;
            }
            moby->state = 6;
            if (vars->respawnTimer != 255) {
                vars->respawnTimer = math_random_int_range(30, 60);
            }
        } else {
            DeleteMoby(moby);
            break;
        }
        moby->hit_slot = 255;
        break;
    case 6:
        vars->f100++;
        if (vars->respawnTimer == 255) {
            break;
        }
        qcopy(&burst, moby->position);
        burst.position[2] += 0.5f;
        burst.position[3] = 1.0f;
        if (fast_bsphere_check(&burst, (float)moby->draw_dist) != -1 || !fast_dec_byte_timer(&vars->respawnTimer)) {
            goto done;
        }
        if (moby->group == 255) {
            moby_set_state(moby, 1, -1);
            moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            moby->collision = ((MobyClass *)moby->pclass)->collision;
            break;
        }
        GetFirstMobyInGroup(&found, moby->group, 0, 0);
        while (found != 0) {
            if (moby != found && !(vec_distance_xy(moby->position, found->position) > 0.1f) && found->state == 1) {
                CrateVars *other = found->pvars;

                if (other->above == 0) {
                    qcopy(moby->position, found->position);
                    moby->position[2] += 1.0f;
                    other->above = moby;
                    vars->below = found;
                    vars->above = 0;
                    moby->state = 1;
                    moby->in_view = 1;
                    moby->flags &= ~MOBY_HIDDEN;
                    moby->collision = ((MobyClass *)moby->pclass)->collision;
                    moby->flags |= MOBY_IS_TARGET;
                    break;
                }
            }
            GetNextMobyInGroup(&found, found, 0, 0);
        }
        if (moby->state != 1) {
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            moby->state = 1;
            vars->above = 0;
            vars->below = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            moby->collision = ((MobyClass *)moby->pclass)->collision;
        }
        goto done;
    case 5:
        if (moby->command == 0) {
            moby->command = 149;
            vars->savedColor = (long long)moby->light;
        } else if (moby->command >= 13 && hit != 0) {
            moby->command = FloatToInt(((math_random_float_range(5.0f, 15.0f)) * 5.0f + 2.0f) * 0.16666667f);
        }
        if (moby->command % 50 == 47 || moby->command == 11) {
            PlayMobySound(1, 32, moby);
        }
        if (moby->command % 50 > 33 || moby->command < 12) {
            set_moby_color(moby, 200, 64, 64);
        } else {
            moby->light = vars->savedColor;
        }
        if (moby->command == 1 || g_hero.state.control_mode == 22) {
            moby->light = vars->savedColor;
            DestroyCrate_pal(moby, 1, 0);
            crate_drop_loot_pal(moby);
        }
        moby->hit_slot = 255;
        moby->command--;
        break;
    case 4:
        if (fast_dec_byte_timer(&moby->command)) {
            moby->state = 1;
            moby->flags &= ~MOBY_HIDDEN;
        }
done:
        moby->hit_slot = 255;
        break;
    }
}
