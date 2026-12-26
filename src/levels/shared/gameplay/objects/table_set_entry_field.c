#include "common.h"
#include "units.h"
#include "structs/gs_packet.h"
#include "pvars/collectable_pickup.h"
#include "pvars/taxi.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/math.h"
#include "structs/world_quad.h"
#include "structs/map.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw5Vars {
    /* 0x00 */ u8 pad_00[0x50];
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ u32 unk_58;
} GfxDraw5Vars;

typedef struct {
    s32 pad0;
    s32 pad1;
    s32 pad2;
    s32 fieldC;
} L06Entry;


extern s32 level_find_key_in_pair_table();

extern u8 g_map_visited_flags[] __attribute__((sda));
extern u8 g_progress_flag __attribute__((sda));
extern int g_game_l06_frame_counter __attribute__((sda));
extern void hud_show_pickup_notice(void);

extern MapPoint g_table_entries[];

/* Looks up a table entry from an id and stores a value in it. */
/* rac1-decomp src/overlays/shared/npc_dialog_and_pad_history.c: set_moby_map_point_state() */
void table_set_entry_field(int moby, int state) {
    int point = level_find_key_in_pair_table(moby, state);
    if (point != -1) {
        g_table_entries[point].state = state;
    }
}

/* A path of the level: points joined by straight pieces. */
typedef struct LevelPath {
    s32 count;
    s32 pad04[3];
    /* 0x10 count of them. w is the length of the piece that starts here; until the camera starts it can be a field of
       view in degrees (0 for none). In a path that is a wall it is not 0 where the wall stands: a floor button sets it
       to 0 (FloorButtonVars.wall_mark). On Rilgar also: how far a scenery ship leans at the point, -1 in the first one
       until that is worked out; on the way round of the hoverboard race the number of the branch that starts there, 0
       for none; and on such a branch 1 where the jump starts and 2 where it lands. Some mobys of Hoven, Gaspar and
       Pokitaru read other marks from it. */
    Vec4A points[1];
} LevelPath;

/* Finds the point in a list whose distance from a given point is closest to a wanted distance. Returns its index. */
/* rac1-decomp src/overlays/shared/particle_spawns_and_path_splines.c: select_point_index_by_distance() */
int vec_find_point_nearest_wanted_distance(void *pos, LevelPath *path, float target) {
    int best = 0;
    int i;
    float best_difference = 1e11f;
    for (i = 0; i < path->count; i++) {
        float distance = fast_vec_dist(&path->points[i], pos);
        if (math_fabs(distance - target) < best_difference) {
            best_difference = distance;
            best = i;
        }
    }
    return best;
}

extern void ref_L06_0039A2F0_00(void *, s32, s32);

/* Looks for a matching record in a small list and updates it, or adds a new record at the end of the list. */
void save_moby_bytes(s32 valueA, s32 valueB, Moby *owner, s32 mode, s32 *list)
{
    char *newEntry;
    s32 count;
    s32 index;
    s32 tag = mode;
    s16 key;
    s16 subtype = owner->uid;
    s16 classId = owner->oclass;

    if (mode == 1)
        key = (s16)(valueA - (s32)owner);
    else
        key = (s16)(valueA - *(u16 *)&owner->pvars);

    for (index = 0; index < list[0]; index++) {
        char *entry = (char *)list + 4 + index * 16;
        if (*(s32 *)entry != key) continue;
        if (*(u16 *)(entry + 8) != valueB) continue;
        if (subtype != *(s16 *)(entry + 0xC)) continue;
        if (classId != *(s16 *)(entry + 0xE)) continue;
        tag = *(s16 *)(entry + 0xA);
        if (tag != 0) {
            ref_L06_0039A2F0_00(entry + 4, valueA, valueB);
            return;
        }
    }
    count = list[0];
    newEntry = (char *)list + 4 + count * 16;
    list[0] = count + 1;
    *(s32 *)newEntry = key;
    ref_L06_0039A2F0_00(newEntry + 4, valueA, valueB);
    *(u16 *)(newEntry + 8) = valueB;
    *(s16 *)(newEntry + 0xA) = tag;
    *(s16 *)(newEntry + 0xC) = subtype;
    *(s16 *)(newEntry + 0xE) = classId;
}

/* Updates a collectable pickup (moby class 750): it waits for the hero to touch it, gives the item, then shrinks and fades away. */
void collectable_pickup_update(Moby *moby)
{
    CollectablePickupVars *vars = moby->pvars;
    float scale, inverse;
    switch ((u8)moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        if (!g_map_visited_flags[vars->visited_flag]) moby_set_state(moby, 1, -1);
        else DeleteMoby(moby);
        break;
    case 1:
        if (vec_distance_xy(moby->position, g_hero.motion.pos) < 2.0f &&
            math_fabs(moby->position[2] - g_hero.motion.pos[2]) < 2.0f) {
            moby_mark_flag_and_append_to_list(vars->visited_flag);
            moby_set_state(moby, 2, -1);
            moby->flags |= MOBY_OWN_MATRIX;
            vars->timer = 180;
        }
        if (vars->visited_flag == 24 && g_progress_flag) {
            moby_mark_flag_and_append_to_list(24);
            moby_set_state(moby, 2, -1);
            moby->flags |= MOBY_OWN_MATRIX;
            vars->timer = 180;
        }
        break;
    case 2:
        if ((moby->flags ^ 1) & 1) {
            scale = FastVecLength(moby->rot_rows);
            ApproachValue(&scale, 0, PER_SEC(4));
            inverse = 2.0f - scale;
            vec_scale_to_length(moby->rot_rows, moby->rot_rows, scale);
            vec_scale_to_length(moby->rot_rows[1], moby->rot_rows[1], scale);
            vec_scale_to_length(moby->rot_rows[2], moby->rot_rows[2], inverse);
            if (scale <= 0) {
                moby->in_view = 0;
                moby->flags |= MOBY_HIDDEN;
            }
        }
        gfx_add_draw_callback_first(hud_show_pickup_notice, moby);
        if ((g_game_l06_frame_counter ^ 1) & 1) vars->frames++;
        if (fast_dec_word_timer((int *)&vars->timer)) {
            ApproachValue(&vars->alpha, 0, PER_SEC(3));
            if (vars->alpha <= 0) DeleteMoby(moby);
        } else {
            ApproachValue(&vars->alpha, 1, PER_SEC(3));
        }
        break;
    }
}

/* Returns 1 if this is a Taxi moby that is in one of its flying states (2 to 6). */
s32 taxi_is_flying(Moby *moby) {
    if (moby->oclass != MOBY_CLASS_TAXI)
        return 0;
    return (u32)(moby->state - 2) < 5;
}

extern char g_path_l17_table[];
extern char g_path_point_template[];

/* Same body as platform_attach_path_to_lift, with this function's own callees. */
/* Moves a set of seven local points to follow the moby, and stores them in a shared table entry. */
void path_update_attached_point_table(Moby *moby)
{
    TaxiVars *vars;
    char *outPoint;
    char *sourcePoint;
    char *position;
    char *matrix;
    int tableEntry;
    int i;

    vars = moby->pvars;
    tableEntry = vars->table_entry;
    if (tableEntry == -1)
        return;
    tableEntry = *(int *)(g_path_l17_table + tableEntry * 4);
    if (*(int *)tableEntry != 7)
        return;
    matrix = moby->rot_rows;
    position = moby->position;
    sourcePoint = g_path_point_template;
    outPoint = tableEntry + 0x10;
    for (i = 6; i >= 0; i--) {
        matrix_mul_vec3(outPoint, sourcePoint, matrix);
        sourcePoint += 0x10;
        FastVecAdd(outPoint, outPoint, position);
        outPoint += 0x10;
    }
    g_hero.path_constrain_pending = vars->table_entry;
}

/* Draws a flat textured square twice, the second one slightly in front, as the look of the swaying effect moby. */
void gfx_draw_double_layer_quad(Moby *moby)
{
    WorldQuad q;
    GfxDraw5Vars *vars = moby->pvars;
    if (((u8 *)vars)[0x4D]) {
        q.uv[0][0] = 0; q.uv[0][1] = 0; q.uv[1][0] = 0; q.uv[1][1] = 1;
        q.uv[2][0] = 1; q.uv[2][1] = 0; q.uv[3][0] = 1; q.uv[3][1] = 1;
    } else {
        q.uv[0][0] = 0; q.uv[0][1] = 0; q.uv[1][0] = 1; q.uv[1][1] = 0;
        q.uv[2][0] = 0; q.uv[2][1] = 1; q.uv[3][0] = 1; q.uv[3][1] = 1;
    }
    vars->unk_58 &= 0xFFFFFF;
    vars->unk_58 += (u8)(s8)moby->alpha << 24;
    q.colors[0] = q.colors[1] = q.colors[2] = q.colors[3] = vars->unk_58;
    q.clamp = GS_CLAMP_REPEAT;
    VU1_addGSregister(GS_REG_ALPHA, GS_BLEND_ADD | GS_BLEND_FIXED(128));
    VU1_addGSregister(GS_REG_TEX1, GS_TEX1_SMOOTH);
    VU1_addGSregister(GS_REG_TEST, GS_DEPTH_CLOSER);
    gfx_init_quad_packet_state(&q, ((u8 *)vars)[0x4E], 0, 0x80);
    moby_compute_local_point(moby, q.corners[0], 0, vars->unk_50, -vars->unk_54);
    moby_compute_local_point(moby, q.corners[1], 0, vars->unk_50, vars->unk_54);
    moby_compute_local_point(moby, q.corners[2], 0, -vars->unk_50, -vars->unk_54);
    moby_compute_local_point(moby, q.corners[3], 0, -vars->unk_50, vars->unk_54);
    draw_world_quad(&q, 0, 0);
    gfx_init_quad_packet_state(&q, ((u8 *)vars)[0x4F], 0, 0x80);
    VU1_addGSregister(GS_REG_TEST, GS_DEPTH_CLOSER);
    moby_compute_local_point(moby, q.corners[0], -0.001f, vars->unk_50, -vars->unk_54);
    moby_compute_local_point(moby, q.corners[1], -0.001f, vars->unk_50, vars->unk_54);
    moby_compute_local_point(moby, q.corners[2], -0.001f, -vars->unk_50, -vars->unk_54);
    moby_compute_local_point(moby, q.corners[3], -0.001f, -vars->unk_50, vars->unk_54);
    draw_world_quad(&q, 0, 0);
}

extern s32 g_camera_l06_state_ptr;

/* Sets a camera distance value, unless the camera is switched off. */
void cam_set_follow_distance(float distance) {
    s32 cameraState = g_camera_l06_state_ptr;
    if (*(s16 *)(cameraState + 0x86) == 0)
        *(float *)(*(s32 *)(cameraState + 0x70) + 0x24C) = distance;
}

/* Separate camera activate, update and exit entries, shared by seven levels. */
/* Empty camera activate entry. */
void cam_activate_noop(void *camera)
{
}

/* Empty camera update entry. */
void cam_update_noop(void *camera)
{
}

/* Empty camera exit entry. */
void cam_exit_noop(void *camera)
{
}
