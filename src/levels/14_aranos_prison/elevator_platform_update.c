#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/elevator_platform.h"

typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef struct { char pad[0x38]; float height; char tail[0x44]; } Projection;

extern char g_sound_state[];
extern void func_321F58();
extern void func_328DA8(void *, void *, void *, void *);
extern float math_fabs(float);
extern int IsPointInCuboid(void *, int);
extern float math_step_value_toward_target(void *, void *, float, float, float, float);
extern int PlayMobySound(int, int, void *);
extern void snd_stop_voice(int);
extern void DeleteMoby(void *);
extern void gfx_draw_moby_edge_lines(char *, int);
extern void lift_clamp_group_riders(char *);
extern int group_is_linked_to_owner(char *), group_is_misaligned(char *);
extern int TryClaimNotice(int, int, int);
extern unsigned int g_pad_held_flags NOT_SDA;
/* Retail reads the same projection-table pointer absolutely in state 1 and
 * through $gp in state 2. Both declarations bind the same storage. */
extern Projection *g_platform_projection_table __attribute__((sda));
extern Projection *D_L14_001B268C_gp SDATA(D_L14_001B268C);
extern char g_identity_l14_matrix[] __attribute__((sda));
extern float vec_distance_xy(void *, void *);

/* Move between the initial height and the projection-table height, updating
 * the collision displacement and keeping the movement sound active. */
/* Updates moby classes 2792 and 2793: a platform that rises and lowers between two heights when the player calls it, and carries the player. */
void elevator_platform_update(Moby *self) {
    Vec move_delta, velocity;
    ElevatorPlatformVars *vars = self->pvars;
    float target, speed;
    int active, blocked;

    switch ((unsigned char)(s8)self->state) {
    case 0:
        if (!vars || vars->cuboid_index == -1) {
            DeleteMoby(self);
            return;
        }
        {
            float originalHeight = self->position[2];
            vars->unk_7C = 0;
            vars->original_height = originalHeight;
        }
        gfx_draw_moby_edge_lines(self, 0);
        func_321F58(self, 1, -1);
        break;
    case 1:
        active = 0;
        if (g_hero.ground_moby == self && g_hero.grounded_frames) {
            lift_clamp_group_riders(self);
            if (!vars->unk_6C || group_is_linked_to_owner(self) || group_is_misaligned(self)) {
                TryClaimNotice(4, 0x279A, 1);
                {
                    int flags = g_pad_held_flags & 0x10;
                    active = flags != 0;
                }
            }
        } else {
            /* Keeping the distance guard in each height case lets the
             * compiler share the floating-point branch, as retail does. */
            if (vars->unk_7C) {
                if (g_hero.motion.pos[2] - vars->original_height > -0.25f) {
                    if (vec_distance_xy((&g_hero.motion), self->position) < 24.0f)
                        active = 1;
                }
            } else {
                Hero *player = &g_hero;
                if (math_fabs(player->motion.pos[2] - g_platform_projection_table[vars->cuboid_index].height) < 1.0f) {
                    if (vec_distance_xy((&player->motion), self->position) < 24.0f)
                        active = 1;
                }
            }
        }
        if (active) {
            func_321F58(self, 2, -1);
            vars->unk_7C = (vars->unk_7C + 1) & 1;
            gfx_draw_moby_edge_lines(self, 1);
        }
        break;
    case 2:
        if (vars->unk_7C)
            target = D_L14_001B268C_gp[vars->cuboid_index].height;
        else
            target = vars->original_height;
        speed = 0.00111111114f;
        blocked = 0;
        if (vars->unk_7C && g_hero.motion.pos[2] < self->position[2] - 1.0f &&
            IsPointInCuboid((&g_hero.motion), vars->cuboid_index)) {
            blocked = 1;
            target += 1.5f;
            speed = 0.00222222228f;
        }
        if (!blocked && math_fabs(self->position[2] - target) <= vars->unk_74) {
            self->position[2] = target;
            vars->unk_74 = 0.0f;
            func_321F58(self, 1, -1);
            gfx_draw_moby_edge_lines(self, 0);
            {
                char *collision = (char *)vars + 0x20;
                func_328DA8(collision, g_identity_l14_matrix, self->rot, self->rot);
            }
        } else {
            math_step_value_toward_target(&self->position[2], &vars->unk_74, target, 0.00055555557f, speed, 0.166666672f);
            velocity.q = 0;
            velocity.f[2] = vars->unk_74;
            move_delta.q = velocity.q;
            func_328DA8((char *)vars + 0x20, &move_delta, self->rot, self->rot);
        }
        break;
    }
    if (math_fabs(vars->unk_74) > 0.01f) {
        unsigned char *sound_entry = (unsigned char *)g_sound_state + vars->sound * 0x70;
        if (*(char **)(sound_entry + 0x88) != self || !sound_entry[0x74])
            vars->sound = PlayMobySound(0, 4, self);
    } else {
        int sound_slot = vars->sound;
        if (sound_slot != -1) {
            unsigned char *sound_entry = (unsigned char *)g_sound_state + sound_slot * 0x70;
            if (*(char **)(sound_entry + 0x88) == self && sound_entry[0x74])
                snd_stop_voice(sound_slot);
        }
        vars->sound = -1;
    }
}
