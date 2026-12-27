#include "common.h"
#include "moby_classes.h"
#include "pvars/brawler_legs.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"

#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

extern char g_brawler_target_position[] SDATA(D_L02_001B03F0);
extern char *g_moby_pool_start_l02;
extern void func_PAL_002A0F68(void *);
#define PRIVATE (*(char **)(actor + 0x68))
#define ATTACHMENT (*(char **)(PRIVATE + 0x260))
#define CHILD (D_L02_001B359C + *(int *)(PRIVATE + 0x244) * 0x100)
typedef struct { char pad[0x34]; unsigned short flags; char pad36[0xC2]; float heading; } ActorFlags;

/* Reinitializes an actor and its child, attaching the three active effect slots. */
void ReinitializeActorAndChild_pal(char *actor, int use_alt_state) {
    BrawlerLegsVars *state = PRIVATE;
    VecQuad joint_matrix[4];
    int health;
    state->info.health = (float)state->info.max_health;
    ((Moby *)actor)->in_view = 1;
    ((Moby *)actor)->flags &= ~MOBY_HIDDEN;
    health = (((Moby *)actor)->pclass)->collision;
    ((Moby *)actor)->flags = (((Moby *)actor)->flags | 0x1000) & 0xFFFD;
    ((Moby *)actor)->collision = health;
    ((Moby *)actor)->ray_collision = 0;
    ((Moby *)actor)->unk_7F = 0;
    state->info.morph = 1;
    qcopy(((Moby *)actor)->position, g_brawler_target_position);
    *(char **)(PRIVATE + 0x260) = CreateMoby(MOBY_CLASS_ROTATING_BOUNCING_EFFECT);
    if (ATTACHMENT != 0) {
        *(unsigned char *)(ATTACHMENT + 0x30) = ((Moby *)actor)->update_dist;
        *(unsigned short *)(ATTACHMENT + 0x32) = (unsigned short)((Moby *)actor)->draw_dist;
        *(unsigned char *)(ATTACHMENT + 0x31) = 1;
        *(long long *)(ATTACHMENT + 0x38) = (long long)((Moby *)actor)->light;
        refresh_moby_spatial_bounds(ATTACHMENT);
        *(int *)(ATTACHMENT + 0x98) = 0;
        ((Moby *)ATTACHMENT)->flags |= MOBY_NO_UPDATE;
        ((Moby *)ATTACHMENT)->flags &= ~MOBY_HIDDEN;
        *(unsigned char *)(ATTACHMENT + 0x31) = 1;
    }
    moby_transform_joint_point(actor, 0, joint_matrix);
    qcopy(CHILD + 0x10, &joint_matrix[3]);
    ((Moby *)actor)->rot[2] = fast_arc_tan(g_hero.motion.pos[0] - ((Moby *)actor)->position[0], g_hero.motion.pos[1] - ((Moby *)actor)->position[1]);
    ((ActorFlags *)CHILD)->heading = fast_arc_tan(g_hero.motion.pos[0] - ((Moby *)actor)->position[0], g_hero.motion.pos[1] - ((Moby *)actor)->position[1]);
    func_PAL_002A0F68(CHILD);
    refresh_moby_spatial_bounds(CHILD);
    refresh_moby_spatial_bounds_from_basis(CHILD);
    ((Moby *)CHILD)->flags &= ~MOBY_HIDDEN;
    *(unsigned char *)(CHILD + 0x31) = 1;
    *(int *)(CHILD + 0x98) = ((Moby *)CHILD)->pclass->collision;
    if (state->part_170.attached == 0) {
        FastMemSet(&state->part_170, 0, 0x40);
        AttachManipulator(CHILD, 2, &state->part_170);
    }
    if (state->part_1B0.attached == 0) {
        FastMemSet(&state->part_1B0, 0, 0x40);
        AttachManipulator(CHILD, 3, &state->part_1B0);
    }
    if (state->part_1F0.attached == 0) {
        FastMemSet(&state->part_1F0, 0, 0x40);
        AttachManipulator(CHILD, 4, &state->part_1F0);
    }
    if (use_alt_state == 0) {
        moby_set_state(actor, 2, 0);
        state->hit_source = 0;
    } else moby_set_state(actor, 4, 0);
    state->unk_288 = ((s32)(FloatToInt(math_random_float_range(600.0f, 1200.0f))) * 5 + 2) / 6;
    state->is_hurt = 0;
    state->phase = 0;
    if (state->flash != 0) {
        state->flash = 0;
        set_moby_color(actor, state->color, state->color_2, state->color_3);
        *(short *)((char *)state + 0x142) = 1;
    }
}
