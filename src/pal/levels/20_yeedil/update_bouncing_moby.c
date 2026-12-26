#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/yeedil_boss.h"

/* The private data of the object, as far as this file uses it. */
typedef struct UpdateBouncingMobyVars {
    /* 0x00 */ u8 pad_00[0x7C];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ u8 pad_80[0x60];
    /* 0xE0 */ f32 unk_E0;
    /* 0xE4 */ u8 pad_E4[0x14];
    /* 0xF8 */ f32 unk_F8;
    /* 0xFC */ u8 pad_FC[0x134];
    /* 0x230 */ s32 path_index;
} UpdateBouncingMobyVars;

typedef struct {
    unsigned char pad0[0x30];
    float f30;
    float f34;
    unsigned char pad1[0x48];
} Rec_42550;
extern float g_yeedil_grab_turn_scale __attribute__((sda));
extern float g_yeedil_jump_velocity_scale __attribute__((sda));
extern Rec_42550 *g_linked_moby_table;
extern float ApproachValue(float *, float, float);
extern void StepAngleTowardTarget(char *, int, float, float);
extern float vec_distance_xy(char *, char *);
extern float coll_probe_ground_height_below(void *, int, float);
extern float fast_arc_tan(float, float);
extern int moby_start_effect_from_entry(char *, float);
extern int PlayMobySound(int, int, char *);

/* Makes the enemy fall and bounce on the ground while it turns toward the hero or its target. Returns 1 when the bouncing has stopped. (PAL) */
int UpdateBouncingMoby_pal(Moby *moby) {
    Moby *self = moby;
    UpdateBouncingMobyVars *vars = moby->pvars;
    Hero *hero;
    char *hero_pos;
    float value;
    int link_index;
    Rec_42550 *linked;

    ApproachValue(&self->anim_speed, 1.0f, 0.040000003f);

    if (self->prev_state == 2) {
        StepAngleTowardTarget((char *)vars + 0x1804, 1, 0.0f, g_yeedil_grab_turn_scale * 0.00017453295f);
    }
    value = vars->unk_F8;
    hero = &g_hero;
    self->position[2] += value;

    vars->unk_F8 -= vars->unk_7C;

    if (hero->state.current == HERO_STATE_SURFACE_HURT) {
        float value;
        hero_pos = &hero->motion;
        value = vec_distance_xy(hero_pos, self->position);
        if (value <= 4.0f) {
            value = hero->motion.pos[2];
            value += 5.0f;
            hero->motion.pos[2] = value;
            value = coll_probe_ground_height_below(hero_pos, 0, 0.5f);
            hero->motion.pos[2] = value;
            hero->move_lock_timer = 5;
            hero->collision_off_frames = 5;
        }
        link_index = vars->path_index;
        linked = (Rec_42550 *)((link_index << 7) + (unsigned int)g_linked_moby_table);
        value = fast_arc_tan(linked->f30 - self->position[0], linked->f34 - self->position[1]);
        moby_start_effect_from_entry(self, value);

    } else {
        moby_start_effect_from_entry(self, fast_arc_tan(
            hero->motion.pos[0] - self->position[0],
            hero->motion.pos[1] - self->position[1]));
    }

    if (self->position[2] <= vars->unk_E0) {
        float velocity;
        self->position[2] = vars->unk_E0;
        PlayMobySound(0, 0, self);
        velocity = vars->unk_F8 * -g_yeedil_jump_velocity_scale;
        vars->unk_F8 = velocity;
        if (velocity < 0.020000001f) {
            vars->unk_F8 = 0;
            return 1;
        }
    }
    return 0;
}

extern float g_yeedil_jump_small_angle __attribute__((sda));
extern float g_yeedil_jump_angle __attribute__((sda));
extern float g_yeedil_jump_accel __attribute__((sda));
extern float g_yeedil_jump_height __attribute__((sda));
extern void moby_set_controller_speed_limits(unsigned char *, float, float, float, float);
extern float square_root(float);

/* Gets the enemy ready to jump. It picks the turn speed, remembers the ground height and works out how fast to go up. (PAL) */
void yeedil_boss_start_jump_pal(Moby *actor)
{
    YeedilBossVars *state = actor->pvars;
    moby_set_controller_speed_limits((unsigned char *)actor, 0.0f, 0.0f,
                 g_yeedil_jump_small_angle * 6.981318e-06f,
                 g_yeedil_jump_angle * 0.0003490659f);
    state->unk_7C = g_yeedil_jump_accel * 0.00040000002f;
    state->unk_E0 = coll_probe_ground_height_below(actor->position, 0, 0.5f);
    qzero((char *)state + 0xF0);
    state->unk_F8 = square_root(state->unk_7C * 2.0f * g_yeedil_jump_height);
}
