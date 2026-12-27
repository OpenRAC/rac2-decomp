#include "common.h"
#include "moby_classes.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "vector_math.h"

#include "pvars/sliding_platform.h"
#include "structs/moby.h"
#include "structs/vector.h"

extern float g_sliding_platform_local_offset[4] __attribute__((sda));
extern void anim_start_blended_pal(char *, int, int, int);
extern void chainblade_release_held_actors_pal(char *);

/* Per-frame update for moby class 2581. Updates a lift-like moby that slides along its direction while its animation plays, and keeps a child moby stuck to its joint. */
void sliding_platform_update_l02_pal(Moby *moby) {
    float start_pos[4] __attribute__((aligned(16)));
    /* Separate initial and final query events use four measured local vectors. */
    float move_delta[4] __attribute__((aligned(16)));
    float joint_pos[4] __attribute__((aligned(16)));
    float rotated_offset[4] __attribute__((aligned(16)));
    SlidingPlatformVars *vars = moby->pvars;
    VecQuad *source_row;
    VecQuad *dest_row;
    int i;
    qcopy(start_pos, moby->position);
    switch (moby->state) {
    case 0:
        vars->actor_10 = 0;
        vars->actor_14 = 0;
        vars->actor_18 = 0;
        moby_set_state(moby, 2, -1);
        if (moby->next_seq != 0) anim_start_blended_pal(moby, 0, 0, 0);
        moby->anim_speed = 0.0f;
        vec_scale_to_length(move_delta, moby->rot_rows[1], 2.0f);
        FastVecAdd(moby->position, moby->position, move_delta);
        qcopy(vars, moby->position);
        vars->child = CreateMoby(MOBY_CLASS_HIDDEN_GATE);
        if ((void *)vars->child == 0) return;
        vars->child->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
        vars->child->update_dist = moby->update_dist;
        vars->child->draw_dist = 0;
        moby_transform_joint_to_world(moby, 0, joint_pos);
        matrix_mul_vec3(rotated_offset, g_sliding_platform_local_offset, moby->rot_rows);
        FastVecAdd(joint_pos, rotated_offset, joint_pos);
        {
            Moby *child = vars->child;
            qcopy(child->position, joint_pos);
            refresh_moby_spatial_bounds(child);
        }
        {
            VecQuad *row = (VecQuad *)moby->rot_rows;
            VecQuad *out = (VecQuad *)vars->child->rot_rows;
            int count = 0;
            do {
                qcopy(out, row);
                count++;
                row++;
                out++;
            } while (count < 3);
        }
        mat_normalize_columns(vars->child->rot_rows);
        refresh_moby_spatial_bounds_from_basis(vars->child);
        vars->child->flags |= MOBY_NO_UPDATE | MOBY_NO_BOUNDS;
        break;
    case 1:
        if (moby_enters_state(moby)) vars->timer_22 = 16;
        if (!FastDecTimer(&vars->timer_22)) {
            vec_scale_to_length(move_delta, moby->rot_rows[1], 2.0f / IntToFloat(16));
            FastVecAdd(moby->position, moby->position, move_delta);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            qcopy(moby->position, vars);
            moby->anim_speed = 0.0f;
            moby_set_state(moby, 2, -1);
        }
        break;
    case 3:
        if (moby_enters_state(moby)) vars->timer_22 = 16;
        if (!FastDecTimer(&vars->timer_22)) {
            vec_scale_to_length(move_delta, moby->rot_rows[1], -2.0f / IntToFloat(16));
            FastVecAdd(moby->position, moby->position, move_delta);
        }
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            moby->anim_speed = 0.0f;
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        moby_set_state(moby, 5, -1);
        moby->anim_speed = 1.0f;
        if (moby->next_seq != 1) anim_start_blended_pal(moby, 1, 0, 0);
        chainblade_release_held_actors_pal(moby);
        break;
    case 5:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            vars->timer_20 = 75;
            moby->anim_speed = 0.0f;
            moby_set_state(moby, 6, -1);
        }
        break;
    case 6:
        if (!vars->timer_20) {
        moby->anim_speed = 1.0f;
        if (moby->next_seq != 2) anim_start_blended_pal(moby, 2, 0, 0);
        moby_set_state(moby, 7, -1);
        } else {
            FastDecTimer(&vars->timer_20);
        }
        break;
    case 7:
        if (moby->anim_flags & MOBY_ANIM_ENDED) {
            if (moby->next_seq != 3) anim_start_blended_pal(moby, 3, 0, 0);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    if ((void *)vars->child && moby->anim_speed != 0.0f) {
        moby_transform_joint_to_world(moby, 0, move_delta);
        matrix_mul_vec3(joint_pos, g_sliding_platform_local_offset, moby->rot_rows);
        FastVecAdd(move_delta, joint_pos, move_delta);
        {
            Moby *child = vars->child;
            qcopy(child->position, move_delta);
            refresh_moby_spatial_bounds(child);
        }
        {
        Moby *child_matrix = vars->child;
        source_row = (VecQuad *)moby->rot_rows;
        dest_row = (VecQuad *)child_matrix->rot_rows[0];
        for (i = 0; i < 3; i++) {
            *dest_row = *source_row;
            source_row++;
            dest_row++;
        }
        mat_normalize_columns(child_matrix->rot_rows[0]);
        }
        refresh_moby_spatial_bounds_from_basis(vars->child);
        vars->child->flags |= MOBY_NO_UPDATE | MOBY_NO_BOUNDS;
    }
}
