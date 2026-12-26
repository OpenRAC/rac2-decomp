#include "common.h"
extern char *CreateMoby(int);
struct EffectState98 {
    short timer, duration, delay, pad6;
    float scale2, scale4, fade, scale;
    int visible, pad1c, a2, a3, a4, a5, a6, pad34, pad38, a7;
};
struct Camera98 {
    char pad0[0x140];
    float position[4];
    char pad150[0x10];
    float shake;
    int pad164, duration, timer;
    char pad170[0x200];
    float forward[4];
};
extern struct Camera98 g_camera_l05_state;
extern void func_306660(void *, void *, void *);
extern void func_3068F8(void *, void *, float);
extern void func_33C3F8(void *, void *, int);
extern void func_306748(void *, void *, void *);
extern int func_307840(void *, float);
extern float func_3067D8(void *, void *);
extern float func_306720(void *, void *);
extern float func_306C38(float);
extern void EmitScaledParticleBurst(void *, void *);
/* Creates an explosion effect moby (class 0x12E8) at `position`, facing the hero, with the given
   size and particle counts, and emits its particle burst. If it is on screen and within 48 units
   of the hero, `shake` starts a camera shake. Returns the moby, or 0. */
char *space_explosion_emit_burst(void *position, int shake, int debris_count, int smoke_count, int a4, int spark_count, int a6, int alternate_sparks, float size)
{
    float to_hero[4], normal[4], bounds[4], from_hero[4];
    char *moby;
    struct EffectState98 *pvars;
    moby = CreateMoby(0x12e8);
    if (moby) {
        pvars = *(struct EffectState98 **)(moby + 0x68);
        *(unsigned char *)(moby + 0x30) = 0xff;
        *(unsigned short *)(moby + 0x32) = 0xff;
        moby[0x20] = 0;
        qcopy(moby + 0x10, position);
        *(float *)(moby + 0x1c) = 1.0f;
        func_306660(to_hero, g_camera_l05_state.position, moby + 0x10);
        func_3068F8(to_hero, to_hero, 1.0f);
        func_33C3F8(moby + 0x10, normal, 1);
        qcopy(moby + 0xc0, to_hero);
        func_306748(moby + 0xd0, moby + 0xc0, normal);
        func_3068F8(moby + 0xd0, moby + 0xd0, 1.0f);
        func_306748(moby + 0xe0, moby + 0xd0, moby + 0xc0);
        *(float *)(moby + 0xcc) = *(float *)(moby + 0xdc) = *(float *)(moby + 0xec) = 0.0f;
        pvars->duration = pvars->timer = 60;
        pvars->scale2 = size * 2.0f;
        pvars->scale4 = size * 4.0f;
        pvars->a2 = debris_count;
        pvars->a3 = smoke_count;
        pvars->a4 = a4;
        pvars->a5 = spark_count;
        pvars->a6 = a6;
        pvars->a7 = alternate_sparks;
        pvars->scale = size;
        qcopy(bounds, moby + 0x10);
        bounds[3] = size * 3.0f;
        if (func_307840(bounds, 128.0f) == 1) {
            pvars->delay = 10;
            pvars->fade = 0.1f;
            if (func_3067D8(position, g_camera_l05_state.position) < 48.0f && shake) {
                char *camera = (char *)&g_camera_l05_state;
                *(int *)(camera + 0x16c) = 0;
                *(int *)(camera + 0x168) = 40;
                *(float *)(camera + 0x160) = 0.075f;
            }
            if (pvars->visible) {
                func_306660(from_hero, moby + 0x10, g_camera_l05_state.position);
                func_3068F8(from_hero, from_hero, 1.0f);
                if (1.57079637f - func_306C38(func_306720(from_hero, g_camera_l05_state.forward)) < 0.45378566f)
                    pvars->visible = 1;
                else
                    pvars->visible = 0;
            }
        } else {
            pvars->delay = 0;
            pvars->visible = 0;
        }
        EmitScaledParticleBurst(moby, normal);
    }
    return moby;
}
