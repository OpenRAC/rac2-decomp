#include "common.h"
#include "structs/moby_blocks.h"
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
#include "pvars/crate_drop_loot.h"

/* CrateUpdate: per-frame update of a crate, after RAC1's crate_update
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

extern void GroundAttachedUpdate(Moby *);
extern void *moby_spawn_linked_child(Moby *, int);
extern void DestroyCrate(Moby *, int, CrateHit *);
extern int coll_process_hit(void *, float, int, Moby *, void *);

/* Updates a crate each frame. It handles hits, breaking, detonating, and coming back after a while. */
void CrateUpdate(Moby *moby)
{
    CrateBurst burst;
    float position[4] __attribute__((aligned(16)));
    Moby *found;
    CrateDropLootVars *vars = moby->pvars;
    Impact *hit;
    int touched;
    TargetInfo *coll = &vars->info;

    if (vars->flags & 0xC) {
        if (vars->frame != g_level_frame_count) {
            UpdateCrateStackMotion(moby);
        }
    }
    if (vars->above == 0) {
        *(unsigned short *)&coll->unk_1E |= 1;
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
        vec_clear_128(vars->velocity);
        moby->state = CRATE_STANDS;
        vars->unk_0A8 = 0;
        if (moby->oclass == MOBY_CLASS_AMMO_CRATE) {
            vars->frame++;
        }
        if (vars->unk_0CC == 0) {
            vars->flags |= 0x14;
            if ((vars->flags ^ 1) & 1) {
                GroundAttachedUpdate(moby);
            }
        }
        vars->linked = 0;
        if (moby->oclass == MOBY_CLASS_AMMO_CRATE) {
            vars->unk_0C6 = 100;
        } else if (moby->oclass == MOBY_CLASS_NANOTECH_CRATE) {
            vars->linked = moby_spawn_linked_child(moby, 0);
        } else if (moby->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE) {
            vars->linked = moby_spawn_linked_child(moby, 1);
        }
        break;
    case CRATE_STANDS:
        if (moby_enters_state(moby)) {
            vars->unk_100 = 0;
        }
        if (moby->oclass == MOBY_CLASS_EXPLOSIVE_CRATE &&
            (g_hero.moby_ahead == moby || g_hero.coll_hit_moby == moby ||
             (g_hero.ground_moby == moby && g_hero.air_frames == 0) ||
             g_hero.ledge_moby == moby || touched)) {
            if (g_hero.state.control_mode == HERO_MODE_GRIND) {
                DestroyCrate(moby, 1, 0);
                crate_drop_loot(moby);
                break;
            }
            moby->command = 0;
            moby->state = CRATE_BURNS;
            break;
        }
        if (hit != 0 && hit->damage > 0.0f) {
            int doHit = 1;

            if (moby->oclass == MOBY_CLASS_METAL_CRATE && !(hit->flags & 0x20000)) {
                doHit = 0;
            }
            if (moby->oclass == MOBY_CLASS_EXPLOSIVE_CRATE) {
                moby->state = CRATE_BURNS;
                if (hit->flags & 0x20000) {
                    moby->command = 1;
                } else {
                    moby->command = FloatToInt(math_random_float_range(5.0f, 15.0f));
                }
                vars->saved_color = (long long)moby->light;
                doHit = 0;
            }
            if (doHit) {
                DestroyCrate(moby, moby->oclass == MOBY_CLASS_EXPLOSIVE_CRATE, (CrateHit *)hit);
                crate_drop_loot(moby);
            }
            moby->hit_slot = 255;
        }
        break;
    case 2:
        if (--moby->command == 255) {
            moby->hit_slot = 255;
            moby->state = CRATE_STANDS;
        }
        break;
    case CRATE_BREAKS:
        if (moby->oclass == MOBY_CLASS_EXPLOSIVE_CRATE && vars->burst_frame < 21) {
            float radius;
            int target;

            burst.moby = moby;
            burst.f1C = 2.0f;
            qcopy(&burst, moby->rot_rows[0]);
            burst.f20 = 0;
            vec_scale_to_length(position, moby->rot_rows[2], 0.5f);
            FastVecAdd(position, position, moby->position);
            radius = IntToFloat(vars->burst_frame) * 0.05f;
            burst.f14 = 1;
            coll_process_hit(position, radius + radius, 16, moby, &burst);
            burst.f14 = 0x30000;
            target = coll_process_hit(position, radius * 3.0f, 16, g_hero.moby, 0);
            if (target != 0) {
                moby_queue_knockback_for_nodes(moby, position, g_nearby_mobys, target, g_hero.moby, 0x10000, 0, 0x30000, 4.0f, 1.0f, 1.0f);
            }
            vars->burst_frame++;
        } else if (vars->respawns != 0) {
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            moby->collision = 0;
            if (moby->bolts >= 2) {
                moby->bolts = 1;
            }
            moby->state = CRATE_IS_GONE;
            if (vars->respawn_timer != 255) {
                vars->respawn_timer = math_random_int_range(30, 60);
            }
        } else {
            DeleteMoby(moby);
            break;
        }
        moby->hit_slot = 255;
        break;
    case CRATE_IS_GONE:
        vars->unk_100++;
        if (vars->respawn_timer == 255) {
            break;
        }
        qcopy(&burst, moby->position);
        burst.position[2] += 0.5f;
        burst.position[3] = 1.0f;
        if (fast_bsphere_check(&burst, (float)moby->draw_dist) != -1 || !fast_dec_byte_timer(&vars->respawn_timer)) {
            goto done;
        }
        if (moby->group == 255) {
            moby_set_state(moby, CRATE_STANDS, -1);
            moby->flags = (moby->flags & ~(MOBY_HIDDEN | MOBY_NO_ANIM)) | 0x1000;
            moby->collision = ((MobyClass *)moby->pclass)->collision;
            break;
        }
        GetFirstMobyInGroup(&found, moby->group, 0, 0);
        while (found != 0) {
            if (moby != found && !(vec_distance_xy(moby->position, found->position) > 0.1f) && found->state == 1) {
                CrateDropLootVars *other = found->pvars;

                if (other->above == 0) {
                    qcopy(moby->position, found->position);
                    moby->position[2] += 1.0f;
                    other->above = moby;
                    vars->below = found;
                    vars->above = 0;
                    moby->state = CRATE_STANDS;
                    moby->in_view = 1;
                    moby->flags &= ~MOBY_HIDDEN;
                    moby->collision = ((MobyClass *)moby->pclass)->collision;
                    moby->flags |= MOBY_IS_TARGET;
                    break;
                }
            }
            GetNextMobyInGroup(&found, found, 0, 0);
        }
        if (moby->state != CRATE_STANDS) {
            moby->position[2] = coll_probe_ground_height_below(moby->position, 0, 0.5f);
            moby->state = CRATE_STANDS;
            vars->above = 0;
            vars->below = 0;
            moby->in_view = 1;
            moby->flags &= ~MOBY_HIDDEN;
            moby->collision = ((MobyClass *)moby->pclass)->collision;
        }
        goto done;
    case CRATE_BURNS:
        if (moby->command == 0) {
            moby->command = 179;
            vars->saved_color = (long long)moby->light;
        } else if (moby->command >= 16 && hit != 0) {
            moby->command = FloatToInt(math_random_float_range(5.0f, 15.0f));
        }
        if (moby->command % 60 == 57 || moby->command == 13) {
            PlayMobySound(1, 32, moby);
        }
        if (moby->command % 60 > 40 || moby->command < 15) {
            set_moby_color(moby, 200, 64, 64);
        } else {
            moby->light = vars->saved_color;
        }
        if (moby->command == 1 || g_hero.state.control_mode == 22) {
            moby->light = vars->saved_color;
            DestroyCrate(moby, 1, 0);
            crate_drop_loot(moby);
        }
        moby->hit_slot = 255;
        moby->command--;
        break;
    case 4:
        if (fast_dec_byte_timer(&moby->command)) {
            moby->state = CRATE_STANDS;
            moby->flags &= ~MOBY_HIDDEN;
        }
done:
        moby->hit_slot = 255;
        break;
    }
}
