#include "include_asm.h"



#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct NotakObjectStartVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} NotakObjectStartVars;

/* The private data of the object, as far as this file uses it. */
typedef struct WakeActorsVars {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} WakeActorsVars;

extern void FastVecAdd(char *, char *, char *);
extern int FloatToInt(float);
extern void set_moby_color(char *, int, int, int);
extern void vec_scale_to_length(char *, char *, float);
extern int g_machine_hit_counter __attribute__((sda));
extern int g_machine_hit_flag __attribute__((sda));
extern void moby_fade_out_update_pal();
extern void object_start_tumble(char *);
extern int FloatToInt(float);

/* Pushes the moby away and starts its tumbling fall with a burst of effects. */
void object_start_tumble_pal(Moby *moby)
{
    NotakObjectStartVars *vars = moby->pvars;
    int red;

    FastVecAdd(moby->position, moby->position, vars);
    red = FloatToInt((float)g_machine_hit_counter * 1.5f);
    set_moby_color(moby, red, FloatToInt((float)g_machine_hit_counter * 1.25f), g_machine_hit_counter);
    if (g_machine_hit_flag != 0) {
        vec_scale_to_length(vars, vars, 0.14000002f);
        vars->unk_08 = vars->unk_08 + 0.22000001f;
        *(unsigned int *)&moby->update = (unsigned int)moby_fade_out_update_pal;
        moby->scale = moby->scale * 0.75f;
        set_moby_color(moby, 0x10, 0x10, 0x10);
    }
}


extern void moby_set_state(char *, int, int);
extern void *moby_get_hit(char *, int, int);
extern int PlayMobySound(int, int, char *);
extern void part_spawn_scaled_bolts_pal(char *, int, float);
extern void DeleteMoby(char *);
extern void FastVecScale(char *, char *, float);
extern void part_spawn_debris_mask_pal(char *, int, void *, int, float, float, float, float);

/* A breakable object: waits to be hit, then bursts into particles and disappears. */
void breakable_l06_object_update_pal(Moby *moby)
{
    char *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->flags |= 0x800;
        moby_set_state((char *)moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit((char *)moby, 0x4010000, 0) != 0) {
            if (*(int *)vars == 0) {
                moby_set_state((char *)moby, 2, -1);
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2: {
        char impulse[16];

        FastVecScale(impulse, (char *)moby->rot_rows[1], -0.040000003f);
        part_spawn_debris_mask_pal((char *)moby, 7, impulse, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(0, 0, (char *)moby);
        part_spawn_scaled_bolts_pal((char *)moby, 1, 0.0f);
        DeleteMoby((char *)moby);
        break;
    }
    }
}



/* Same breakable object behaviour as breakable_l06_object_update_pal, used by another object type. */
void breakable_object_alt_update_pal(Moby *moby)
{
    char *vars = moby->pvars;

    switch (moby->state) {
    case 0:
        moby->flags |= 0x800;
        moby_set_state((char *)moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit((char *)moby, 0x4010000, 0) != 0) {
            if (*(int *)vars == 0) {
                moby_set_state((char *)moby, 2, -1);
            }
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2: {
        char impulse[16];

        FastVecScale(impulse, (char *)moby->rot_rows[1], -0.040000003f);
        part_spawn_debris_mask_pal((char *)moby, 7, impulse, 0xFF, 3.0f, 6.0f, 3.0f, 6.0f);
        PlayMobySound(0, 0, (char *)moby);
        part_spawn_scaled_bolts_pal((char *)moby, 1, 0.0f);
        DeleteMoby((char *)moby);
        break;
    }
    }
}


extern short *g_group_l06_id_lists[];
extern char *g_moby_l06_table[] __attribute__((sda));
extern float math_random_angle(void);
extern void part_emit_spark_burst_remove_pal(char *);
extern void anim_start_blended_pal(char *, int, int, int);

/* When hit, wakes up the actors in its linked groups and then removes itself. */
void wake_actors_trigger_update_pal(Moby *obj)
{
    WakeActorsVars *data;
    char *hit;
    short *list, *cursor;
    Moby *target;
    char *state;
    if (obj->state == 0) {
        obj->flags |= 0x800;
        obj->state = 1;
    }
    data = obj->pvars;
    hit = (char *)moby_get_hit((char *)obj, 0x10000, 0);
    if (hit && *(short *)(*(char **)(hit + 0x20) + 0xAA) != 0xFE5) {
        if (*(int *)data == 255) { part_emit_spark_burst_remove_pal((char *)obj); return; }
        {
            list = g_group_l06_id_lists[*(int *)data];
            if (list == 0) { part_emit_spark_burst_remove_pal((char *)obj); return; }
            {
                cursor = list;
                do {
                    target = g_moby_l06_table[0] + ((*cursor & 0x7FFF) << 8);
                    if ((signed char)target->state >= 0 && target->oclass == 0xBBA) {
                        state = target->pvars;
                        if (*(float *)(state + 0x20) > 0.0f) {
                            *(float *)(state + 0x5A4) = math_random_angle();
                            qcopy(state + 0x5B0, state + 0x460);
                            *(short *)(state + 0x24C) = 0xE1;
                            target->state = 4;
                            anim_start_blended_pal(target, 6, 0, 8);
                            *(int *)(state + 0x5A0) = 0;
                            *(short *)(state + 0x492) = 0;
                            target->state = 5;
                            target->behavior = 1;
                        }
                    }
                } while (*cursor++ >= 0);
            }
        }
        if (data->unk_04 == 255) goto destroy;
        list = g_group_l06_id_lists[data->unk_04];
        if (list == 0) {
 destroy:
            part_emit_spark_burst_remove_pal((char *)obj); return;
        }
        {
            cursor = list;
            do {
                target = g_moby_l06_table[0] + ((*cursor & 0x7FFF) << 8);
                if ((signed char)target->state >= 0 && target->oclass == 0xBBA) {
                    state = target->pvars;
                    *(float *)(state + 0x5A4) = math_random_angle();
                    qcopy(state + 0x5B0, state + 0x460);
                    *(short *)(state + 0x24C) = 0xE1;
                    target->state = 4;
                    anim_start_blended_pal(target, 6, 0, 8);
                    target->state = 5;
                    target->behavior = 1;
                }
            } while (*cursor++ >= 0);
        }
        part_emit_spark_burst_remove_pal((char *)obj);
    }
    obj->hit_slot = MOBY_NO_HIT;
}


