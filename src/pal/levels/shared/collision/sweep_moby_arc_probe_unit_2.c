#include "common.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/hero.h"

extern float g_vehicle_probe_vectors[8][4];
extern float g_vehicle_ground_points[8][4];
extern float g_gravity_direction[4] __attribute__((sda));
extern float g_coll_hit_position[4];
extern float g_coll_hit_normal[4] __attribute__((sda));
extern int g_ground_align_override;
extern float g_vehicle_probe_lift __attribute__((sda));
extern float g_vehicle_ground_angle_scale __attribute__((sda));
extern float g_vehicle_ground_lerp_rate __attribute__((sda));
extern int CollLine(void *, void *, int, void *, int);
extern float FastSin(float), FastCos(float);


