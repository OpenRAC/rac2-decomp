#include "common.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/breakable_object4050.h"
#include "pvars/breakable_object_alt.h"
#include "pvars/wake_actors.h"
#include "structs/moby.h"
#include "structs/impact.h"

typedef struct NotakObjectStartVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} NotakObjectStartVars;

/* The private data of the object, as far as this file uses it. */

extern int g_machine_hit_counter __attribute__((sda));
extern int g_machine_hit_flag __attribute__((sda));
extern void moby_fade_out_update_pal();

/* Pushes the moby away and starts its tumbling fall with a burst of effects. */
void object_start_tumble_pal(Moby *moby)
{
    NotakObjectStartVars *vars = moby->pvars;
    int red;

    FastVecAdd(moby->position, moby->position, vars);
    red = FloatToInt((float)g_machine_hit_counter * 1.5f);
    set_moby_color(moby, red, FloatToInt((float)g_machine_hit_counter * 1.25f), g_machine_hit_counter);
    if (g_machine_hit_flag != 0) {
        vec_scale_to_length(vars, vars, PAL_SPEED(PER_SEC(7)));
        vars->unk_08 = vars->unk_08 + PAL_SPEED(PER_SEC(11));
        moby->update = moby_fade_out_update_pal;
        moby->scale = moby->scale * 0.75f;
        set_moby_color(moby, 0x10, 0x10, 0x10);
    }
}

extern void part_spawn_scaled_bolts_pal(char *, int, float);
extern void part_spawn_debris_mask_pal(char *, int, void *, int, float, float, float, float);

/* A breakable object: waits to be hit, then bursts into particles and disappears. */
void breakable_object_update_l06_pal(Moby *moby)
{
    BreakableObject4050Vars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->flags |= 0x800;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0) {
            if (vars->unk_00 == 0) {
                moby_set_state(moby, 2, -1);
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2: {
        char offset[16];

        FastVecScale(offset, moby->rot_rows[1], -PAL_SPEED(PER_SEC(2)));
        part_spawn_debris_mask_pal(moby, 7, offset, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(0, 0, moby);
        part_spawn_scaled_bolts_pal(moby, 1, 0.0f);
        DeleteMoby(moby);
        break;
    }
    }
}

/* Same breakable object behaviour as breakable_object_update_l06_pal, used by another object type. */
void breakable_object_alt_update_pal(Moby *moby)
{
    BreakableObjectAltVars *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->flags |= 0x800;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0) {
            if (vars->unk_00 == 0) {
                moby_set_state(moby, 2, -1);
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2: {
        char offset[16];

        FastVecScale(offset, moby->rot_rows[1], -PAL_SPEED(PER_SEC(2)));
        part_spawn_debris_mask_pal(moby, 7, offset, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(0, 0, moby);
        part_spawn_scaled_bolts_pal(moby, 1, 0.0f);
        DeleteMoby(moby);
        break;
    }
    }
}

extern short *g_moby_group_lists_l06[];
extern Moby *g_moby_pool_start_l06[] __attribute__((sda));
extern void part_emit_spark_burst_remove_pal(char *);
extern void anim_start_blended_pal(char *, int, int, int);

/* When hit, wakes up the actors in its linked groups and then removes itself. */
void wake_actors_trigger_update_pal(Moby *moby)
{
    WakeActorsVars *vars;
    Impact *hit;
    short *id_list, *id_cursor;
    Moby *actor;
    char *actor_vars;
    if (moby->state == 0) {
        moby->flags |= 0x800;
        moby->state = 1;
    }
    vars = moby->pvars;
    hit = moby_get_hit(moby, 0x10000, 0);
    if (hit && *(short *)(*(char **)(&hit->source) + 0xAA) != 0xFE5) {
        if (vars->first_group == 255) { part_emit_spark_burst_remove_pal(moby); return; }
        {
            id_list = g_moby_group_lists_l06[vars->first_group];
            if (id_list == 0) { part_emit_spark_burst_remove_pal(moby); return; }
            {
                id_cursor = id_list;
                do {
                    actor = &g_moby_pool_start_l06[0][*id_cursor & 0x7FFF];
                    if ((signed char)actor->state >= 0 && actor->oclass == MOBY_CLASS_PATROL_SHOOTER) {
                        actor_vars = actor->pvars;
                        if (*(float *)(actor_vars + 0x20) > 0.0f) {
                            *(float *)(actor_vars + 0x5A4) = math_random_angle();
                            qcopy(actor_vars + 0x5B0, actor_vars + 0x460);
                            *(short *)(actor_vars + 0x24C) = 0xE1;
                            actor->state = 4;
                            anim_start_blended_pal(actor, 6, 0, 8);
                            *(int *)(actor_vars + 0x5A0) = 0;
                            *(short *)(actor_vars + 0x492) = 0;
                            actor->state = 5;
                            actor->behavior = 1;
                        }
                    }
                } while (*id_cursor++ >= 0);
            }
        }
        if (vars->second_group == 255) goto destroy;
        id_list = g_moby_group_lists_l06[vars->second_group];
        if (id_list == 0) {
 destroy:
            part_emit_spark_burst_remove_pal(moby); return;
        }
        {
            id_cursor = id_list;
            do {
                actor = &g_moby_pool_start_l06[0][*id_cursor & 0x7FFF];
                if ((signed char)actor->state >= 0 && actor->oclass == MOBY_CLASS_PATROL_SHOOTER) {
                    actor_vars = actor->pvars;
                    *(float *)(actor_vars + 0x5A4) = math_random_angle();
                    qcopy(actor_vars + 0x5B0, actor_vars + 0x460);
                    *(short *)(actor_vars + 0x24C) = 0xE1;
                    actor->state = 4;
                    anim_start_blended_pal(actor, 6, 0, 8);
                    actor->state = 5;
                    actor->behavior = 1;
                }
            } while (*id_cursor++ >= 0);
        }
        part_emit_spark_burst_remove_pal(moby);
    }
    moby->hit_slot = 255;
}
