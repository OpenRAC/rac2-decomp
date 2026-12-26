#include "common.h"
#include "structs/camera_view.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "game/render.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/moby.h"
/* pickup_start_fly_if_idle_pal, the PAL copy of pickup_start_fly_if_idle: the same C, where rename pickup_start_fly_to_target becomes pickup_start_fly_to_target_pal. */

#define RAC2_T_V4_F213135AA
#define RAC2_T_WORKER_F9E2CD219
#define RAC2_T_OWNER_F9E2CD219


typedef struct {
    u8 field00[6];
    short field06;
    u8 field08[4];
    f32 field0C;
    u32 field10;
    u32 field14;
    u32 field18;
    u32 field1C;
    u32 field20;
} NativeCompactHeader;


    extern int g_hit_break_count;

extern Vec4f g_surface_grid_built_points[];
extern void moby_sort_entries_by_distance(void *);


extern void projectile_move_owner_entries(void *);


extern int g_hit_break_count;

extern void moby_sort_entries_by_distance(void *);


typedef struct {
    u8 pad000[0x140]; float position[4];
    u8 pad150[0x3C8 - 0x150]; float heightOffset;
} SurfaceCamera;
extern SurfaceCamera g_active_camera;
extern Vec4f g_surface_grid_height_points[];
/* Relocates serialized header offsets and compacts each row in its original storage. */

#ifndef RAC2_T_V4_F213135AA
#endif

#ifndef RAC2_T_WORKER_F9E2CD219
#endif

#ifndef RAC2_T_OWNER_F9E2CD219
#endif

/* relocates serialized offsets and compacts16-byte rows in their original storage using captured sourcewords */
NativeCompactHeader *data_relocate_header_and_pack_rows(NativeCompactHeader *header);

/* scales a float argument by a field of the object into a stack buffer, then calls a second routine with the object, its flags, the buffer and three float arguments */
int pickup_start_fly_to_target_pal(char *obj, char *obj2, float x, float y);

/* Starts the pickup flying toward its target, but only if it is in the idle state. */
int pickup_start_fly_if_idle_pal(Moby *obj, char *obj2)
{
    if (obj->state != 3)
        return 3;
    return pickup_start_fly_to_target_pal(obj, obj2, 0.0f, 0.0f);
}

/* Resolve the player onto the surface grid and blend their height into it. */


/* Regenerate the 8 by 8 mesh from four surface control points. */
/* Takes the position of the owner's child, and lets the child's motion take it over
   once the motion is of the right kind and is not busy. */
/* The table of hundred objects and the three helpers it uses sit at another
   address in every program, so they have no address of their own. */

/* Walks the table of objects and lets every entry the owner owns move it. */
void projectile_move_owner_entries(void *owner);

typedef struct { float x, y, z, w; } EffectVector __attribute__((aligned(16)));

extern CameraPosition g_facing_glow_camera;

/* Draw three shrinking, independently colored layers facing the camera. */
extern CameraPosition g_small_glow_camera;
/* Packet initialization has distinct boot and level catalogue identities. */
/* Draw three shrinking, independently colored layers facing the camera. */
/* The same as moby_follow_attached_motion: the retail holds the two copies byte for byte the same. */
extern CameraPosition g_facing_glow_2_camera;

/* Draw three shrinking, independently colored layers facing the camera. */
