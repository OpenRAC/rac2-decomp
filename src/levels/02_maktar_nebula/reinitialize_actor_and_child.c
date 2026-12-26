#include "common.h"
#include "pvars/brawler_legs.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
/* Position window; complete surrounding storage extent is unknown. */
extern char g_brawler_target_position[] SDATA(D_L02_001B03F0);
extern char *g_moby_l02_pool;
extern void func_002A0F48(void *);
extern void func_002A05A8(void *);
extern void func_002A10E8(void *);
#define PRIVATE (*(char **)((u8 *)actor + 0x68))
#define ATTACHMENT (*(char **)(PRIVATE + 0x260))
#define CHILD (D_L02_001B359C + *(int *)(PRIVATE + 0x244) * 0x100)
/* Reinitializes an actor and its child, attaching the three active effect slots. */
void ReinitializeActorAndChild(Moby *actor, int use_alt_state) {
    BrawlerLegsVars *state = PRIVATE;
    VecQuad joint_matrix[4];
    int hit_points;
    state->info.health = (float)state->info.max_health;
    actor->in_view = 1;
    ((Moby *)actor)->flags &= 0xFFFE;
    hit_points = actor->pclass->collision;
    ((Moby *)actor)->flags = (((Moby *)actor)->flags | 0x1000) & 0xFFFD;
    actor->collision = hit_points;
    actor->ray_collision = 0;
    actor->unk_7F = 0;
    state->info.morph = 1;
    qcopy(actor->position, g_brawler_target_position);
    *(char **)(PRIVATE + 0x260) = CreateMoby(0xA4C /* moby class 2636 */);
    if (ATTACHMENT != 0) {
        *(unsigned char *)(ATTACHMENT + 0x30) = actor->update_dist;
        *(unsigned short *)(ATTACHMENT + 0x32) = (unsigned short)actor->draw_dist;
        *(unsigned char *)(ATTACHMENT + 0x31) = 1;
        *(long long *)(ATTACHMENT + 0x38) = *(long long *)&actor->light;
        func_002A0F48(ATTACHMENT);
        *(int *)(ATTACHMENT + 0x98) = 0;
        ((Moby *)ATTACHMENT)->flags |= 2;
        ((Moby *)ATTACHMENT)->flags &= 0xFFFE;
        *(unsigned char *)(ATTACHMENT + 0x31) = 1;
    }
    moby_transform_joint_point(actor, 0, joint_matrix);
    qcopy(CHILD + 0x10, &joint_matrix[3]);
    actor->rot[2] = fast_arc_tan(g_hero.motion.pos[0] - actor->position[0], g_hero.motion.pos[1] - actor->position[1]);
    ((Moby *)CHILD)->rot[2] = fast_arc_tan(g_hero.motion.pos[0] - actor->position[0], g_hero.motion.pos[1] - actor->position[1]);
    func_002A05A8(CHILD);
    func_002A0F48(CHILD);
    func_002A10E8(CHILD);
    ((Moby *)CHILD)->flags &= 0xFFFE;
    *(unsigned char *)(CHILD + 0x31) = 1;
    *(int *)(CHILD + 0x98) = *(int *)(*(char **)(CHILD + 0x24) + 0x10);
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
    *(short *)((char *)state + 0x288) = FloatToInt(math_random_float_range(600.0f, 1200.0f));
    state->is_hurt = 0;
    state->phase = 0;
    if (state->flash != 0) {
        state->flash = 0;
        set_moby_color(actor, state->color, state->color_2, state->color_3);
        *(short *)((char *)state + 0x142) = 1;
    }
}
