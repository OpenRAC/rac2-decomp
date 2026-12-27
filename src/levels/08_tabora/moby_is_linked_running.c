#include "common.h"
#include "pvars/progress.h"
#include "structs/moby.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/particles.h"

/* the level's object-handle table: a pointer global holding the base of 0x100-byte entries */

extern Moby *g_moby_pool_start_l08 __attribute__((sda));

/* handle is valid and the entry's class byte is a live one */
/* Tells whether the linked object is running (or when there is no link, says yes). */
s32 moby_is_linked_running_l08(s32 mobyIndex)
{
    Moby *mobyTable;
    s32 byteOffset;

    if (mobyIndex != -1) {
        mobyTable = g_moby_pool_start_l08;
        byteOffset = mobyIndex << 8;
        return *(u8 *)((u8 *)mobyTable + byteOffset + 0x20) >= 3;
    }
    return 1;
}

/* handle is valid and the entry's class byte is a live one */
/* Tells whether the linked object is running (or when there is no link, says yes). */
s32 moby_is_linked_running_2_l08(s32 mobyIndex)
{
    Moby *mobyTable;
    s32 byteOffset;

    if (mobyIndex != -1) {
        mobyTable = g_moby_pool_start_l08;
        byteOffset = mobyIndex << 8;
        return *(u8 *)((u8 *)mobyTable + byteOffset + 0x20) >= 3;
    }
    return 1;
}

/* the entry's two faces are either unset or already gone */
/* Tells whether the linked object is gone (or when there is no link, says yes). */
s32 moby_is_linked_gone_l08(s32 mobyIndex)
{
    Moby *linked;
    s32 gone;

    if (mobyIndex != -1) {
        linked = g_moby_pool_start_l08 + mobyIndex;
        gone = 0;
        if (linked == 0 || linked->state == MOBY_FREE || linked->state == MOBY_DELETED) gone = 1;
        return gone;
    }
    return 1;
}

/* the entry's two faces are either unset or already gone */
/* Tells whether the linked object is gone (or when there is no link, says yes). */
s32 moby_is_linked_gone_2_l08(s32 mobyIndex)
{
    Moby *linked;
    s32 gone;

    if (mobyIndex != -1) {
        linked = g_moby_pool_start_l08 + mobyIndex;
        gone = 0;
        if (linked == 0 || linked->state == MOBY_FREE || linked->state == MOBY_DELETED) gone = 1;
        return gone;
    }
    return 1;
}

/* the entry's two faces are either unset or already gone */
/* Tells whether the linked object is gone (or when there is no link, says yes). */
s32 moby_is_linked_gone_3_l08(s32 mobyIndex)
{
    Moby *linked;
    s32 gone;

    if (mobyIndex != -1) {
        linked = g_moby_pool_start_l08 + mobyIndex;
        gone = 0;
        if (linked == 0 || linked->state == MOBY_FREE || linked->state == MOBY_DELETED) gone = 1;
        return gone;
    }
    return 1;
}

/* the entry's two faces are either unset or already gone */
/* Tells whether the linked object is gone (or when there is no link, says yes). */
s32 moby_is_linked_gone_4_l08(s32 mobyIndex)
{
    Moby *linked;
    s32 gone;

    if (mobyIndex != -1) {
        linked = g_moby_pool_start_l08 + mobyIndex;
        gone = 0;
        if (linked == 0 || linked->state == MOBY_FREE || linked->state == MOBY_DELETED) gone = 1;
        return gone;
    }
    return 1;
}

/* the entry is a live class or an unset one */
/* Tells whether the linked object is running or gone (or when there is no link, says yes). */
s32 moby_is_linked_running_or_gone_l08(s32 mobyIndex)
{
    Moby *linked;
    u32 stateByte;
    s32 ready;

    if (mobyIndex != -1) {
        linked = g_moby_pool_start_l08 + mobyIndex;
        stateByte = linked->state;
        ready = 0;
        if (stateByte >= 3 || linked == 0 || stateByte == MOBY_FREE || stateByte == MOBY_DELETED) ready = 1;
        return ready;
    }
    return 1;
}

/* the entry is a live class or an unset one */
/* Tells whether the linked object is running or gone (or when there is no link, says yes). */
s32 moby_is_linked_running_or_gone_2_l08(s32 mobyIndex)
{
    Moby *linked;
    u32 stateByte;
    s32 ready;

    if (mobyIndex != -1) {
        linked = g_moby_pool_start_l08 + mobyIndex;
        stateByte = linked->state;
        ready = 0;
        if (stateByte >= 3 || linked == 0 || stateByte == MOBY_FREE || stateByte == MOBY_DELETED) ready = 1;
        return ready;
    }
    return 1;
}

extern volatile s32 g_screen_height[] __attribute__((sda));
extern s32 g_screen_width;
extern float g_height_map_ground_height __attribute__((sda));
extern signed char g_height_query_hero_position[];

typedef struct {
    s32 pad[4];
    s32 x;
    s32 y;
    s32 tail[2];
} QueryWork;

/* Looks up the ground height under the object from the level height map, giving -1 when the spot is off the map. */
float level_get_height_map_ground(Moby *moby) {
    QueryWork query;
    float groundHeight;
    s32 positionAddr;

    positionAddr = (int)((ProgressVars *)moby->pvars)->start_position;
    FastVecSub(&query, (s32 *)positionAddr, g_height_query_hero_position);
    groundHeight = FastVecDot(&query, g_height_query_hero_position + 0x230);
    gfx_world_point_to_pixels((s32 *)positionAddr, &query.x, &query.y);
    if (query.x < 0 ||
        query.x >= g_screen_width - 0x10 ||
        query.y < 0 ||
        query.y >= g_screen_height[0] - 8 ||
        !(groundHeight > 0.0f) ||
        part_alloc_effect_slot_l00(-1, (u16)query.x, (u16)query.y, 0x10, 8, 0, &g_height_map_ground_height) == -1) {
        g_height_map_ground_height = -1.0f;
    }
    return g_height_map_ground_height;
}
