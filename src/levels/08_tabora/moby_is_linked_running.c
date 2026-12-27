#include "common.h"
#include "pvars/progress.h"
#include "structs/moby.h"


/* the level's object-handle table: a pointer global holding the base of 0x100-byte entries */

extern Moby *g_moby_pool_start_l08 __attribute__((sda));

/* handle is valid and the entry's class byte is a live one */
/* Tells whether the linked object is running (or when there is no link, says yes). */
s32 moby_l08_is_linked_running(s32 mobyIndex)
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
s32 moby_l08_is_linked_running_2(s32 mobyIndex)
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
s32 moby_l08_is_linked_gone(s32 mobyIndex)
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
s32 moby_l08_is_linked_gone_2(s32 mobyIndex)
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
s32 moby_l08_is_linked_gone_3(s32 mobyIndex)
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
s32 moby_l08_is_linked_gone_4(s32 mobyIndex)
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
s32 moby_l08_is_linked_running_or_gone(s32 mobyIndex)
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
s32 moby_l08_is_linked_running_or_gone_2(s32 mobyIndex)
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
extern void ref_L08_003F76C0_00(void *dest, s32 *position, void *table);
extern float ref_L08_003F76C0_01(void *work, void *table);
extern void ref_L08_003F76C0_02(s32 *position, s32 *x, s32 *y);
extern s32 ref_L08_003F76C0_03(s32 sentinel, u16 x, u16 y, s32 width, s32 rowBytes, s32 flags, float *out);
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
    ref_L08_003F76C0_00(&query, (s32 *)positionAddr, g_height_query_hero_position);
    groundHeight = ref_L08_003F76C0_01(&query, g_height_query_hero_position + 0x230);
    ref_L08_003F76C0_02((s32 *)positionAddr, &query.x, &query.y);
    if (query.x < 0 ||
        query.x >= g_screen_width - 0x10 ||
        query.y < 0 ||
        query.y >= g_screen_height[0] - 8 ||
        !(groundHeight > 0.0f) ||
        ref_L08_003F76C0_03(-1, (u16)query.x, (u16)query.y, 0x10, 8, 0, &g_height_map_ground_height) == -1) {
        g_height_map_ground_height = -1.0f;
    }
    return g_height_map_ground_height;
}
