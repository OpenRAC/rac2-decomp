#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "pvars/elevator_platform.h"
typedef unsigned int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vec;
typedef struct { char pad[0x38]; float height; char tail[0x44]; } Projection;
extern char g_sound_state[];
extern void moby_set_state();
extern void mat_combine_and_store(void *, void *, void *, void *);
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
extern Projection *g_platform_projection_table __attribute__((sda));
extern Projection *D_L14_001B268C_gp SDATA(D_L14_001B268C);
extern char g_identity_l14_matrix[] __attribute__((sda));
extern float vec_distance_xy(void *, void *);

/* Elevator platform update (USA v2.00): moves between the initial height and the projection-table height, updating
 * the collision displacement and keeping the movement sound active. */
void elevator_platform_update_us2(Moby *moby) {
    Vec delta, velocity;
    ElevatorPlatformVars *vars = moby->pvars;
    float target, speed;
    int active, blocked;

    switch ((unsigned char)(s8)moby->state) {
    case 0:
        if (!vars || vars->cuboid_index == -1) {
            DeleteMoby(moby);
            return;
        }
        {
            float original_height = moby->position[2];
            vars->unk_7C = 0;
            vars->original_height = original_height;
        }
        gfx_draw_moby_edge_lines(moby, 0);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        active = 0;
        if (g_hero.ground_moby == moby && g_hero.grounded_frames) {
            lift_clamp_group_riders(moby);
            if (!vars->unk_6C || group_is_linked_to_owner(moby) || group_is_misaligned(moby)) {
                TryClaimNotice(4, 0x12EC, 1);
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
                    if (vec_distance_xy((&g_hero.motion), moby->position) < 24.0f)
                        active = 1;
                }
            } else {
                Hero *player = &g_hero;
                if (math_fabs(player->motion.pos[2] - g_platform_projection_table[vars->cuboid_index].height) < 1.0f) {
                    if (vec_distance_xy((&player->motion), moby->position) < 24.0f)
                        active = 1;
                }
            }
        }
        if (active) {
            moby_set_state(moby, 2, -1);
            vars->unk_7C = (vars->unk_7C + 1) & 1;
            gfx_draw_moby_edge_lines(moby, 1);
        }
        break;
    case 2:
        if (vars->unk_7C)
            target = D_L14_001B268C_gp[vars->cuboid_index].height;
        else
            target = vars->original_height;
        speed = 0.00111111114f;
        blocked = 0;
        if (vars->unk_7C && g_hero.motion.pos[2] < moby->position[2] - 1.0f &&
            IsPointInCuboid((&g_hero.motion), vars->cuboid_index)) {
            blocked = 1;
            target += 1.5f;
            speed = 0.00222222228f;
        }
        if (!blocked && math_fabs(moby->position[2] - target) <= vars->unk_74) {
            moby->position[2] = target;
            vars->unk_74 = 0.0f;
            moby_set_state(moby, 1, -1);
            gfx_draw_moby_edge_lines(moby, 0);
            {
                char *collision = (char *)vars + 0x20;
                mat_combine_and_store(collision, g_identity_l14_matrix, moby->rot, moby->rot);
            }
        } else {
            math_step_value_toward_target(&moby->position[2], &vars->unk_74, target, 0.00055555557f, speed, 0.166666672f);
            velocity.q = 0;
            velocity.f[2] = vars->unk_74;
            delta.q = velocity.q;
            mat_combine_and_store((char *)vars + 0x20, &delta, moby->rot, moby->rot);
        }
        break;
    }
    if (math_fabs(vars->unk_74) > 0.01f) {
        unsigned char *e = (unsigned char *)g_sound_state + vars->sound * 0x70;
        if (*(char **)(e + 0x88) != moby || !e[0x74])
            vars->sound = PlayMobySound(0, 4, moby);
    } else {
        int n = vars->sound;
        if (n != -1) {
            unsigned char *e = (unsigned char *)g_sound_state + n * 0x70;
            if (*(char **)(e + 0x88) == moby && e[0x74])
                snd_stop_voice(n);
        }
        vars->sound = -1;
    }
}
