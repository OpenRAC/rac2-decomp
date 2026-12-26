#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern int FloatToInt(float);
extern void moby_set_state(unsigned char *, int, int);
extern float vec_distance_xy(void *, void *);
extern void moby_set_flag_bit(unsigned char *, int);
extern void moby_mark_table_entry_flagged(unsigned int);
extern void hero_exit_vehicle_mode_us2(int);
typedef struct {
    char reserved00[0xBC];
    unsigned char enabled;
    char reservedBD[0x100 - 0xBD];
} YeedilObject;
extern YeedilObject *g_group_l20_member_table;
extern YeedilObject *yeedilObjectsGp SDATA(D_L20_001B2F9C);
extern struct {
    char reserved00[0x80];
    float position[4];
    char reserved90[0x33C - 0x90];
    unsigned char *owner;
    int active;
} D_00189E20;
typedef struct {
    int objects[4];
    int modes[4];
    float angle;
    int activated;
    unsigned int event;
    int callback;
} YeedilActivation;

/* Runs the glowing floor switch (moby class 4617). When the hero stands on it, it switches on its linked objects and sets off its event (USA v2.00). */
void floor_l20_switch_update_us2(Moby *moby)
{
    float point[4] __attribute__((aligned(16)));
    YeedilActivation *vars = moby->pvars;
    int color;
    if (!vars) return;
    vars->angle = FastAddRotations(vars->angle, 0.10471977f);
    color = FloatToInt((FastSin(vars->angle) * 4.0f - 3.0f) * 128.0f);
    if (color > 128) color = 128;
    else if (color < 32) color = 32;
    if (moby->state == 0) {
        moby->flags |= 0x10;
        moby_set_state(moby, 1, -1);
    } else if (moby->state == 1) {
        float distance;
        moby_transform_joint_to_world((char *)moby, 0, (char *)point);
        distance = vec_distance_xy(g_hero_state.position, point);
        vars->activated = 0;
        if (g_hero_state.owner == moby && g_hero_state.active &&
            distance < moby->scale * 0.5f / *(float *)(moby->pclass + 0x24)) {
            int missing = -1;
            int enabled;
            int *entry;
            int remaining;
            moby_set_state(moby, 2, missing);
            enabled = 1;
            entry = vars->objects;
            for (remaining = 3; remaining >= 0; entry++, remaining--) {
                int index = *entry;
                if (index != missing) {
                    if (entry[4]) {
                        moby_set_flag_bit((unsigned char *)&yeedilObjectsGp[index], enabled);
                    } else {
                        g_group_l20_member_table[index].enabled = enabled;
                    }
                }
            }
            moby_mark_table_entry_flagged(vars->event);
            if (vars->callback) hero_exit_vehicle_mode_us2(0);
        }
        moby->glow_color = color | (0x80 << 24);
    } else if (moby->state == 2) {
        if (!vars->activated) vars->activated = 1;
        {
            unsigned int green = (color << 8) | (0x80 << 24);
            unsigned int blue = color << 16;
            moby->glow_color = blue | green;
        }
    }
}
