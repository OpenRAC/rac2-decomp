/* func_PAL_L00_00394148, the PAL copy of func_L00_00390FF8: the same C, where 3000 becomes 2500;
   func_L00_002C42E0 becomes func_PAL_L00_002C4480; 0.016666668f becomes 0.020000001f. */
#include "common.h"
#include "structs/moby.h"
typedef int Quad __attribute__((mode(TI)));
typedef struct {
    char *owner;
    float speed;
    int field08, field0c, lifetime;
    char *attachment;
    int field18, field1c;
    char *attachment20;
    void *matrix24, *matrix28;
    int field2c;
    char pad30[0x14];
    float field44, field48;
    int field4c;
} TetherState;
typedef struct {
    char pad00[0x110]; float velocity[4]; char pad120[0x21C]; u8 *supportObject;
    char pad340[0x420]; float axis[4]; char pad770[0x1A90]; float matrix[2][16];
    char *current; char pad2284[0xC]; char *object;
} TetherHero;
extern TetherHero g_hero_state;
typedef struct { char pad00[0x20]; u8 state; char pad21[0xF]; u8 updateDist; u8 visible; s16 drawDist; } TetherActor;
extern int g_cinematic_phase_flag[] __attribute__((sda)), g_visibomb_phase_flag[] __attribute__((sda));
extern int g_hero_locked_flag;
extern float g_visibomb_min_speed __attribute__((sda));
extern float g_hero_l00_position[4];
extern char *moby_get_private_value_2(u8 *);
extern float FastVecLength(void *);
extern void level_save_and_dim_lighting(void *), func_002A0F48(void *);
extern char *cam_follow_create(void *);
extern int hero_l00_set_move_state_pal(int a0, int a1);
extern void FastMemSet(void *, int, int), AttachManipulator(u8 *, u32, u8 *);
extern char *tether_create_fin_piece(char *);
extern void hero_copy_field_to_moby(u8 *);
extern int PlayMobySound(int, int, char *), CollLine(void *, void *, int, void *, int), ForceClaimNotice(int, int, int);
extern void gravity_get_up_direction(char *, char *, int), FastVecCross(void *, void *, void *), vec_scale_to_length(void *, void *, float);
extern int part_alloc_effect_slot(void *, int, float, float, float);
/* Creates the active tether actor and its attachments, inheriting the hero's support frame. */
char *visibomb_create_missile_pal(char *owner, char *position, float yaw, float pitch) {
    Moby *actor = CreateMoby(0xAC);
    TetherState *state;
    float start[4] __attribute__((aligned(16)));
    float side[4];
    if (actor) {
        state = actor->pvars;
        g_cinematic_phase_flag[0] = 1;
        g_hero_state.current = actor;
        ((TetherActor *)actor)->updateDist = 0xFF;
        ((TetherActor *)actor)->visible = 1;
        ((TetherActor *)actor)->state = 1;
        ((TetherActor *)actor)->drawDist = 0xFF;
        if (g_hero_locked_flag) {
            actor->rot[2] = 0;
            actor->rot[1] = 0;
        } else {
            actor->rot[2] = yaw;
            actor->rot[1] = pitch;
        }
        actor->rot[0] = 0;
        actor->rot[3] = 0;
        state->matrix24 = g_hero_state.matrix[0];
        state->matrix28 = g_hero_state.matrix[1];
        state->owner = owner;
        qcopy(actor->position, position);
        state->field08 = 0;
        state->field0c = 0;
        if (g_hero_state.supportObject && moby_get_private_value_2(g_hero_state.supportObject))
            state->speed = FastVecLength(g_hero_state.velocity);
        else state->speed = 0;
        state->field18 = 0;
        state->field1c = 0;
        state->attachment = 0;
        state->field44 = 0.4f;
        state->lifetime = 2500;
        level_save_and_dim_lighting(actor);
        func_002A0F48(actor);
        {
            char *attachment = cam_follow_create(actor);
            state->attachment = attachment;
            hero_l00_set_move_state_pal(28, 1);
        }
        FastMemSet(state->matrix24, 0, 64);
        FastMemSet(state->matrix28, 0, 64);
        AttachManipulator((u8 *)actor, 0, state->matrix24);
        AttachManipulator((u8 *)actor, 1, state->matrix28);
        {
            char *attachment = tether_create_fin_piece(actor);
            float dt = g_visibomb_min_speed;
            state->attachment20 = attachment;
            state->field48 = dt * 0.020000001f;
        }
        hero_copy_field_to_moby((u8 *)actor);
        state->field2c = PlayMobySound(0, 4, actor);
        *(Quad *)(start) = *(Quad *)(owner + 0x10);
        start[2] = ((float *)position)[2];
        if (CollLine(start, position, 0, g_hero_state.object, 0)) {
            actor->unk_BC = 1;
            qcopy(actor->position, g_hero_l00_position);
        }
        g_visibomb_phase_flag[0] = 1;
        ForceClaimNotice(6, 0, 1);
        if (g_hero_locked_flag) {
            actor->flags |= 0x100;
            qcopy(actor->rot_rows, g_hero_state.axis);
            gravity_get_up_direction(actor->position, actor->rot_rows[2], 1);
            FastVecCross(side, actor->rot_rows, actor->rot_rows[2]);
            vec_scale_to_length(actor->rot_rows[1], side, 1.0f);
            FastVecCross(actor->rot_rows[2], actor->rot_rows[1], actor->rot_rows);
            actor->rot_rows[0][3] = actor->rot_rows[1][3] = actor->rot_rows[2][3] = 0.0f;
        }
        state->field4c = part_alloc_effect_slot(actor, 0, 1.0f, 1.0f, 1.0f);
    }
    return actor;
}
