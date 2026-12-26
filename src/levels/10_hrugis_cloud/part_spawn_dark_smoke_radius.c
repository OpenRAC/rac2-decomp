#include "common.h"
#include "structs/particle.h"
#include "structs/moby.h"
#include "structs/vector.h"


typedef struct HrugisEffectCamera {
    char pad00[0x140];
    float position[4];
} HrugisEffectCamera;

extern HrugisEffectCamera g_effect_camera;
extern unsigned char *g_smoke_particle_colors;
extern float func_003091E8(float, float);
extern float func_003352B8(float, float);
extern float func_00335258(float, float);
extern float func_00309B38(float, float);
extern void func_0033D090(void *, float, float, float);
extern unsigned char *func_00348DA0(float, float, float, float,
                                    void *, int, void *, int, int);
extern int func_00335200(int, int);
extern int func_00309C90(float);
extern float func_00309C80(int);

/* Throws out one dark puff of smoke from the object, flying away at a random angle. The
   radius sets how far and how fast it goes. */
void part_spawn_dark_smoke_radius(Moby *object, int joint, float radius) {
    float initial[4], point[4], velocity[4];
    float heading, speed, tilt, yaw;
    Particle *particle;
    unsigned char *data;

    *(VecQuad *)initial = *(VecQuad *)object->position;
    heading = func_003091E8(g_effect_camera.position[0] - object->position[0],
                            g_effect_camera.position[1] - object->position[1]);
    point[0] = initial[0] + func_003352B8(0, radius);
    point[1] = initial[1] + func_003352B8(0, radius);
    point[2] = initial[2] + func_003352B8(0, radius);
    speed = func_00335258(radius * 0.008333333767950535f,
                          radius * 0.01666666753590107f);
    tilt = func_003352B8(0, 1.396263599395752f);
    yaw = func_00309B38(heading, func_003352B8(0, 1.5707964897155762f));
    func_0033D090(velocity, speed, yaw, tilt);
    particle = func_00348DA0(0, 1.0f, 1.01f, radius * 210000.0f,
                             point, -1, velocity, 0x307F7F7F, 0);
    if (particle != 0) {
        particle->blend = 0x48;
        particle->timer = func_00335200(40, 70);
        particle->draw_range = func_00309C90(4.0f) + 0x60;
        data = particle->data;
        *(float *)(data + 0x1C) = func_00309C80(func_00335200(1, 10));
        *(int *)(data + 4) = 3;
        data[0xA] = 0x7F;
        data[0xB] = (*(unsigned char *)((char *)particle + 0xA));
        particle->texture = g_smoke_particle_colors[1];
    }
}
