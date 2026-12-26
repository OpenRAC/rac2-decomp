#include "common.h"
#include "pvars/crawler.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/particles.h"


extern int *g_path_list_table[];


extern float coll_box_max_depth_all(VecQuad *, int, float);

extern float coll_box_max_depth_faces(VecQuad *, int, float);

extern float coll_box_max_depth_edges(VecQuad *, int, float);

extern char g_water_spawn_table_zero[];

extern char *g_collision_box_table __attribute__((sda));

extern char *g_collision_face_table __attribute__((sda));

extern char *g_collision_edge_table __attribute__((sda));


extern void water_start_ripple_patch(void *, int);

/* Sets the object to ease toward a target height and resets its blend to 0.2. */
void moby_set_ease_target_height(float value, float *object) {
    object[29] = 0.2f;
    object[28] = value - object[6];
}

/* Measures how far a point is from one corner of a box and keeps the larger of that and the running minimum. */
f32 coll_box_corner_max_dist(char *point, char *basis, char *origin, f32 minimum, f32 scaleX, f32 scaleY, f32 scaleZ) {
    f32 corner[4];
    f32 scaled[4];
    f32 distance;

    FastVecScale(scaled, basis, scaleX);
    FastVecAdd(corner, origin, scaled);
    FastVecScale(scaled, basis + 0x10, scaleY);
    FastVecAdd(corner, corner, scaled);
    FastVecScale(scaled, basis + 0x20, scaleZ);
    FastVecAdd(corner, corner, scaled);
    distance = vec_distance_xy(point, corner);
    if (minimum < distance) minimum = distance;
    return minimum;
}

/* Checks a point against all 27 corner, edge and face samples of a box and keeps the largest result. */
float coll_box_max_depth_all(VecQuad *object, int index, float minimum) {
    char *entry;
    float stepX, stepY, stepZ;

    if (index == -1) return minimum;
    entry = (char *)g_collision_box_table + index * 128;
    for (stepZ = -1.0f; stepZ <= 1.0f; stepZ += 1.0f)
        for (stepY = -1.0f; stepY <= 1.0f; stepY += 1.0f)
            for (stepX = -1.0f; stepX <= 1.0f; stepX += 1.0f)
                minimum = coll_box_corner_max_dist((char *)object, entry, entry + 0x30, minimum, stepX, stepY, stepZ);
    return minimum;
}

/* Checks a point against the six face centres of a box and keeps the largest result. */
float coll_box_max_depth_faces(VecQuad *object, int index, float minimum) {
    char *entry;
    float sign;

    if (index == -1) return minimum;
    entry = (char *)g_collision_face_table + index * 128;
    for (sign = -1.0f; sign <= 1.0f; sign += 2.0f)
        minimum = coll_box_corner_max_dist((char *)object, entry, entry + 0x30, minimum, 0.0f, 0.0f, sign);
    for (sign = -1.0f; sign <= 1.0f; sign += 2.0f)
        minimum = coll_box_corner_max_dist((char *)object, entry, entry + 0x30, minimum, 0.0f, sign, 0.0f);
    for (sign = -1.0f; sign <= 1.0f; sign += 2.0f)
        minimum = coll_box_corner_max_dist((char *)object, entry, entry + 0x30, minimum, sign, 0.0f, 0.0f);
    return minimum;
}

/* Checks a point against the edge samples of a box and keeps the largest result. */
float coll_box_max_depth_edges(VecQuad *object, int index, float minimum) {
    char *entry;
    float stepX, stepY, stepZ;

    if (index == -1) return minimum;
    entry = (char *)g_collision_edge_table + index * 128;
    for (stepZ = -1.0f; stepZ <= 1.0f; stepZ += 1.0f) {
        for (stepX = -1.0f; stepX <= 1.0f; stepX += 2.0f)
            minimum = coll_box_corner_max_dist((char *)object, entry, entry + 0x30, minimum, 0.0f, stepX, stepZ);
        for (stepY = -1.0f; stepY <= 1.0f; stepY += 2.0f)
            minimum = coll_box_corner_max_dist((char *)object, entry, entry + 0x30, minimum, stepY, 0.0f, stepZ);
    }
    return minimum;
}

/* Checks a point against a list of planes and keeps the largest result. */
float coll_plane_list_max_depth(VecQuad *object, int index, float minimum) {
    int *planeList;
    int i;
    if (index == -1) return minimum;
    planeList = g_path_list_table[index];

    for (i = 0; i < *planeList; i++) {
        float planeValue = vec_distance_xy((char *)(planeList + 4) + i * 0x10, object);
        if (minimum < planeValue) minimum = planeValue;
    }
    return minimum;
}

/* Works out how deep a point is inside a combination of volumes, using the largest of the four checks. */
float coll_point_depth_in_volumes(VecQuad *point, int planeListIndex, int cornerBoxIndex, int faceBoxIndex, int edgeBoxIndex) {
    VecQuad pointCopy = *point;
    float depth;
    depth = coll_plane_list_max_depth(&pointCopy, planeListIndex, 0.0f);
    depth = coll_box_max_depth_all(&pointCopy, cornerBoxIndex, depth);
    depth = coll_box_max_depth_faces(&pointCopy, faceBoxIndex, depth);
    return coll_box_max_depth_edges(&pointCopy, edgeBoxIndex, depth);
}

/* Starts the shared effect with the level effect table. */
void water_start_effect(void) {
    render_water_grids(g_water_spawn_table_zero, 7);
}

/* Stops the shared effect with the level effect table. */
void water_stop_effect(void) {
    water_start_ripple_patch(g_water_spawn_table_zero, 7);
}

/* Moves the object's two attached parts to the object. */
void moby_attach_parts(Moby *object) {
    void **partList = object->pvars;
    if (partList[0]) moby_transform_joint_to_world(object, 0, (char *)partList[0] + 0x10);
    if (partList[1]) moby_transform_joint_to_world(object, 1, (char *)partList[1] + 0x10);
}


/* five draws of a random point around the object: a random angle and radius,
   the object's own position added, and the height the driver reads as the
   third component; each point goes to part_l01_spawn_glow */
/* Throws out several small sparks from random points around the object. */
void part_spawn_sparks_around(Moby *object) {
    f32 point[4];
    f32 yOffset;
    f32 angle, radius, speedMax, speedMin;
    CrawlerVars *state;
    int lifetime;
    int i;

    state = object->pvars;
    i = 4;
    do {
        i--;
        angle = math_random_angle();
        radius = math_random_float_range(0.0f, 0.8f);
        speedMin = math_random_float_range(0.0f, 3.5f);
        speedMax = math_random_float_range(3.5f, 8.7f);
        lifetime = math_random_int_range(100, 180);
        point[0] = FastCos(angle) * radius;
        yOffset = FastSin(angle) * radius;
        point[2] = 0.0f;
        point[1] = yOffset;
        FastVecAdd(point, point, object->position);
        point[2] = state->ground_z + 0.025f;
        part_l01_spawn_glow(point, 0x38002028, 0x2020, speedMin, speedMax, lifetime);
    } while (i >= 0);
}
