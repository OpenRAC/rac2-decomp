#include "include_asm.h"

#include "common.h"
#include "pvars/spark_burst2.h"
#include "structs/moby.h"

extern void moby_set_state(void *, int, int);
extern void gfx_add_draw_callback_first(void (*)(void *), void *);
extern void spark_burst_draw_glows(void *);
extern float ApproachValue(void *, float, float);
extern void *SpawnExplosion_pal(void *, int, float, int, int, int, int, int, int, int, int, int, int, float);
extern void set_moby_color(void *, int, int, int);
extern void DeleteMoby(void *);
extern void moby_apply_fade_color_to_linked(void *);
extern int moby_transform_point_and_rotation_by_parent(void *, void *, void *, void *, void *, void *);
extern float g_spark_burst_fade_rate SDATA(D_L04_001B1394);
extern float g_spark_burst_explosion_a SDATA(D_L04_001B1398);
extern int g_spark_burst_explosion_b SDATA(D_L04_001B139C);
extern int g_spark_burst_explosion_c SDATA(D_L04_001B13A0);
extern int g_spark_burst_explosion_d SDATA(D_L04_001B13A4);
extern int g_spark_burst_explosion_e SDATA(D_L04_001B13A8);
extern int g_spark_burst_explosion_f SDATA(D_L04_001B13AC);
extern int g_spark_burst_explosion_g SDATA(D_L04_001B13B0);
extern int g_spark_burst_explosion_h SDATA(D_L04_001B13B4);
extern int g_spark_burst_explosion_i SDATA(D_L04_001B13B8);
extern int g_spark_burst_explosion_j SDATA(D_L04_001B13BC);

/* Updates a spark burst: waits, grows along its path with sparkles, then explodes and fades out (PAL). */
void spark_l04_burst_update_pal(Moby *moby)
{
    float temporary[4];
    SparkBurst2Vars *vars = moby->pvars;
    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        gfx_add_draw_callback_first(spark_burst_draw_glows, moby);
        ApproachValue(&vars->grow, 1.0f, vars->grow_speed);
        if (vars->grow >= 1.0f) {
            moby_set_state(moby, 2, -1);
            SpawnExplosion_pal(vars->explosion_position, 0, g_spark_burst_explosion_a, g_spark_burst_explosion_b, g_spark_burst_explosion_c, g_spark_burst_explosion_d, g_spark_burst_explosion_e, g_spark_burst_explosion_f, g_spark_burst_explosion_g, g_spark_burst_explosion_h, g_spark_burst_explosion_i, g_spark_burst_explosion_j, vars->owner, 20.0f);
        }
        break;
    case 2:
        if (!(vars->fade < 1.0f)) {
            *(unsigned short *)(((unsigned char *)vars->linked) + 0x34) = vars->saved_flags;
            set_moby_color(vars->linked, vars->color_red, vars->color_green, vars->color_blue);
            DeleteMoby(moby);
            return;
        }
        moby_apply_fade_color_to_linked(moby);
        ApproachValue(&vars->fade, 1.0f, g_spark_burst_fade_rate * 0.020000001f);
        break;
    }
    if (vars->parent_moby)
        moby_transform_point_and_rotation_by_parent(moby, (void *)vars->parent_moby, vars, temporary, vars, temporary);
    if (vars->owner) {
        unsigned char *other = vars->linked;
        moby_transform_point_and_rotation_by_parent(other, (void *)vars->owner, other + 0x10, other + 0xf0, other + 0x10, other + 0xf0);
        qcopy(vars->explosion_position, other + 0x10);
    }
}
