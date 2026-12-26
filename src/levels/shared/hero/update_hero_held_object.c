#include "common.h"
#include "structs/hero.h"

/* func_L00_002D5940 is here rather than in L00_002D3798.c because its tuning floats are read
   through $gp (-G8). */

typedef int Quadword __attribute__((mode(TI)));

typedef struct {
    float bounds[4];            /* 0x00; [3] is the radius */
    float position[4];          /* 0x10 */
    unsigned char state;        /* 0x20 */
    char pad21[0x10];
    unsigned char drawn;        /* 0x31 */
    char pad32[0x2];
    unsigned short modeBits;    /* 0x34 */
    char pad36[0x2E];
    void (*update)(void *);     /* 0x64 */
    char pad68[0x42];
    short oClass;               /* 0xAA */
    char padAC[0x14];
    float rotMatrix[3][4];      /* 0xC0 */
    float rotation[4];          /* 0xF0 */
} Moby5940;

typedef struct {
    char pad0000[0x80];
    float position[4];          /* 0x0080 */
    char pad0090[0xC0];
    float velocity[4];          /* 0x0150 */
    char pad0160[0x14];
    float speed;                /* 0x0174 */
    char pad0178[0x1C8];
    int f340;                   /* 0x0340 */
    char pad0344[0x3EC];
    float transform[12];        /* 0x0730 */
    Quadword vector760;         /* 0x0760 */
    Quadword vector770;         /* 0x0770 */
    char pad0780[0xAA0];
    Moby5940 *object;           /* 0x1220 */
    char pad1224[0xC];
    int flags;                  /* 0x1230 */
    char pad1234[0x8];
    unsigned char visible;      /* 0x123C */
    char pad123D[0xB];
    int weapon;                 /* 0x1248 */
    char pad124C[0x254];
    float transitionPos[4];     /* 0x14A0 */
    float transitionRot[4];     /* 0x14B0 */
    float rotation[4];          /* 0x14C0 */
    char pad14D0[0x28];
    float blend;                /* 0x14F8 */
    float blendVelocity;        /* 0x14FC */
    char pad1500[0x4];
    float offsetVelocity;       /* 0x1504 */
    float offset;               /* 0x1508 */
    float offsetTarget;         /* 0x150C */
    float angle;                /* 0x1510 */
    float angleVelocity;        /* 0x1514 */
    char pad1518[0xD78];
    int owner;                  /* 0x2290 */
} Hero5940;

extern char g_cam_follow_matrix[], g_camera_l00_position[], g_hero_l00_position[];
extern Quadword g_hero_saved_vector;
/* Incomplete sda arrays are read with the assembler's lui/load macro, as in retail. */
extern unsigned char g_cheat_flags[] __attribute__((sda));
extern int g_frame_l00_counter[] __attribute__((sda));
extern float g_turn_rate_table[] __attribute__((sda));
extern const float g_turn_rate_scale __attribute__((sda));
extern float g_hero_item_time_scale __attribute__((sda)), g_hero_item_step_scale __attribute__((sda));

extern int hero_is_slot_item_wrench(int);
extern void func_002A0F48(void *);
extern char *level_get_table_entry_address(int);
extern int hero_is_action_allowed(void);
extern void copy_matrix_rotation(void *, void *);
extern f32 ApproachValue(float *, float, float);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern float FastAddRotations(float, float), FastSin(float);
extern void transform_vector(void *, void *, void *), FastVecAdd(void *, void *, void *);
extern void euler_to_matrix(void *, void *), multiply_matrix3x3(void *, void *, void *);
extern void mat_get_euler_angles(void *, void *), mat_build_rotation_from_angles(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *), lerp_vector(void *, void *, void *, float);
extern void quaternion_nlerp(void *, void *, void *, float), quaternion_to_rotation_basis(void *, void *);
extern void FastVecScale(void *, void *, float), vec_scale_to_length(void *, void *, float);
extern int CollLine(void *, void *, int, int, int);
extern float fast_vec_dist(void *, void *);
extern void copy_matrix3x4(void *, void *);

/* Places the hero's held object (g_hero.object): from the weapon's mount offset and
   rotation, a turning bob angle, the blend from the transition pose while blend < 1, and a
   ground probe that limits the vertical offset to [-1.5, 0]. */
void UpdateHeroHeldObject(void) {
    Moby5940 *obj = g_hero.items[0].moby;
    char *mount_data;
    float base_matrix[16], mount_rotation[16], offset[4], point[4], a[4], blended_quat[4];
    float bob_speed, height, scale, target;
    int allowed;

    if (!obj)
        return;
    if (obj->oClass == 0x47 /* moby class 71 */) {
        if (!g_hero.items[0].switch_lock && !obj->state) {
            obj->drawn = 0;
            obj->modeBits |= 1;
        } else {
            obj->drawn = 1;
            obj->modeBits &= ~1;
        }
        return;
    }
    if (hero_is_slot_item_wrench(0)) {
        obj->modeBits |= 1;
        obj->drawn = 0;
        if (obj->update)
            obj->update(obj);
        func_002A0F48(obj);
        return;
    }

    mount_data = level_get_table_entry_address(g_hero.items[0].item_id);
    copy_matrix_rotation(base_matrix, g_cam_follow_matrix);
    qcopy_nc(&base_matrix[12], g_cam_follow_matrix - 0x230);
    base_matrix[15] = 1.0f;
    qcopy_nc(offset, mount_data);
    offset[0] += *(float *)((char *)&g_hero + 0x1508);
    if (g_cheat_flags[0] && !hero_is_action_allowed())
        offset[1] = -offset[1];

    /* Turn rate in degrees per second (FE4 while moving, FE0 otherwise) to radians per frame. */
    if (g_hero.motion.flat_speed > 0.02f)
        bob_speed = g_turn_rate_table[0] * 0.0002908882452175021f;
    else
        bob_speed = g_turn_rate_scale * 0.0002908882452175021f;
    ApproachValue((float *)((char *)&g_hero + 0x1514), bob_speed, 0.006981317885220051f);
    *(float *)((char *)&g_hero + 0x1510) = FastAddRotations(((Hero5940 *)&g_hero)->angle, ((Hero5940 *)&g_hero)->angleVelocity);
    offset[2] += FastSin(*(float *)((char *)&g_hero + 0x1510)) * 0.02f;

    transform_vector(obj->position, offset, base_matrix);
    if (!hero_is_action_allowed())
        FastVecAdd(obj->position, obj->position, (g_hero.motion.platform_carry));
    euler_to_matrix(mount_rotation, mount_data + 0x10);
    multiply_matrix3x3(obj->rotMatrix, base_matrix, mount_rotation);
    mat_get_euler_angles(obj->rotMatrix, obj->rotation);
    mat_build_rotation_from_angles(((float *)((char *)&g_hero + 0x14C0)), obj->rotation);

    if (g_hero.unk_14F8 < 1.0f) {
        math_step_value_toward_target(&g_hero.unk_14F8, (float *)((char *)&g_hero + 0x14FC), 1.0f,
                      g_hero_item_time_scale * 0.016666667f, g_hero_item_step_scale * 0.00027777778f,
                      g_hero_item_time_scale * 0.016666667f);
        matrix_mul_vec3(point, ((float *)((char *)&g_hero + 0x14A0)), ((Hero5940 *)&g_hero));
        FastVecAdd(point, point, (&g_hero.motion));
        lerp_vector(obj->position, point, obj->position, g_hero.unk_14F8);
        mat_build_rotation_from_angles(a, obj->rotation);
        quaternion_nlerp(blended_quat, ((float *)((char *)&g_hero + 0x14B0)), a, g_hero.unk_14F8);
        quaternion_to_rotation_basis(blended_quat, obj->rotMatrix);
    }

    obj->drawn = 1;
    obj->modeBits &= ~1;
    func_002A0F48(obj);

    if ((g_frame_l00_counter[0] ^ 1) & 1) {
        scale = 0.0009765625f;
        height = obj->bounds[3] * scale;
        FastVecScale(point, obj->bounds, scale);
        vec_scale_to_length(a, obj->rotMatrix[1], height * -1.2f);
        FastVecAdd(a, a, point);
        if (CollLine(g_camera_l00_position, a, 0, (int)g_hero.moby, 0)) {
            target = (*(float *)((char *)&g_hero + 0x1508) - height) + fast_vec_dist(g_hero_l00_position, point);
            *(float *)((char *)&g_hero + 0x150C) = target;
            if (target > 0.0f)
                ((Hero5940 *)&g_hero)->offsetTarget = 0.0f;
            else if (target < -1.5f)
                *(float *)((char *)&g_hero + 0x150C) = -1.5f;
        } else {
            *(float *)((char *)&g_hero + 0x150C) = 0;
        }
    }

    math_step_value_toward_target((float *)((char *)&g_hero + 0x1508), (float *)((char *)&g_hero + 0x1504), ((Hero5940 *)&g_hero)->offsetTarget,
                  0.0041666669f, 0.0041666669f, 0.083333336f);
    copy_matrix3x4((g_hero.basis), base_matrix);
    qcopy_nc((Quadword *)g_hero.facing, base_matrix);
    qcopy_nc((Quadword *)g_hero.held_pose_rot, &g_hero_saved_vector);

    allowed = hero_is_action_allowed();
    if (allowed)
        g_hero.items[0].button_mask |= 5;
    if (obj->update)
        obj->update(obj);
    if (allowed)
        ((Hero5940 *)&g_hero)->flags &= ~5;
}

/* func_L00_002D5EB8 */
extern unsigned char g_player_stats[] __attribute__((sda));
extern unsigned char g_collection_progress_flags[] MACRO_ADDR;
extern unsigned char g_item_slot_to_record[];
extern int g_collection_progress_flag;
extern unsigned short g_subtitle_history __attribute__((section(".data")));
extern int g_help_entry_state[];
extern int g_menu_choice_table[] MACRO_ADDR;
extern unsigned char g_item_owned_flags[] MACRO_ADDR;

/* One 0xE0-byte entry of D_L00_00262570, indexed through D_00139568. */
typedef struct {
    int exists;                 /* 0x00 */
    unsigned char state;        /* 0x04 */
    char pad05[0x7];
    int index;                  /* 0x0C */
    char pad10[0x3A];
    short value;                /* 0x4A */
    char pad4C[0x20];
    int limit;                  /* 0x6C */
    char pad70[0x70];
} Entry1269;

extern Entry1269 g_weapon_l00_table[];
extern int math_sum_table_entries_under_limit(int *, int *, int *);
extern void hud_queue_hint_message(int, int);
extern void effect_controller_spawn(void);
extern void module_l00_call_handler_with_arg_4(int);
extern void value_set_entry_by_index(int, int);
extern int snd_play_from_global_bank(int, int, void *);
extern int flag_is_byte_set(void);
extern int menu_count_chain_entries_after_head(int);
extern void gfx_set_screen_pair_run_effect(int, int);
extern void menu_advance_chain_entry(int);
extern void help_show_message_for_id(int);
extern int g_frame_l00_counter_sda __attribute__((sda));

/* Returns 1 for item ids 12, 14, 17, 18 and 53, which count as unlocked or owned one step
   earlier than other items. */
static inline int special(int item)
{
    int is_special = 0;

    switch (item) {
    case 12:
    case 14:
    case 17:
    case 18:
    case 53:
        is_special = 1;
        break;
    }
    return is_special;
}

/* Returns 1 if the item's table entry is in state 2 or higher, or in state 1 for one of the
   special ids. */
static inline int unlocked(Entry1269 *entry, int item)
{
    if (entry->state >= 2 || (entry->state == 1 && special(item)))
        return 1;
    return 0;
}

/* Returns 1 if the item exists and counts at least two chain entries after the head, or one for
   the special ids. */
static inline int owned(int item)
{
    if (g_weapon_l00_table[g_item_slot_to_record[item]].exists) {
        int chain_count = menu_count_chain_entries_after_head(item);
        if (chain_count >= 2 || (chain_count == 1 && special(item)))
            return 1;
    }
    return 0;
}

/* Checks the player's weapons and gadgets each frame: updates the item count, plays the unlock effects, and gives the final reward once everything is collected. */
void hero_update_collection_progress(void)
{
    int count, item, j, all_complete;

    if ((g_frame_l00_counter[0] & 15) == 1 && g_frame_l00_counter[0] != 1)
        return;
    count = 4;
    {
        int *progress_table = ((int *)&g_hero.unk_2530);
        math_sum_table_entries_under_limit(progress_table, progress_table - 1, &count);
    }
    for (j = 0; j < 10; j++)
        if (g_collection_progress_flags[j])
            count++;
    if (*(int *)g_player_stats != count) {
        if (g_frame_l00_counter_sda >= 11 && *(int *)g_player_stats < count) {
            if (!g_subtitle_history)
                hud_queue_hint_message(0x9A9, 0);
            effect_controller_spawn();
            module_l00_call_handler_with_arg_4(0x168);
            value_set_entry_by_index(0x1235, -1);
            snd_play_from_global_bank(6, 0, 0);
        }
        g_hero.health.hp = count;
        *(int *)g_player_stats = count;
    }

    for (item = 0; item < 56; item++) {
        if ((g_weapon_l00_table + g_item_slot_to_record[item])->state) {
            if (!flag_is_byte_set())
                continue;
            if (menu_count_chain_entries_after_head(item) == 1)
                continue;
        }
        {
            Entry1269 *entry = &g_weapon_l00_table[g_item_slot_to_record[item]];
            int is_state_3 = 0;
            if (entry->exists)
                is_state_3 = entry->state == 3;
            if (is_state_3)
                continue;
        }
        if (menu_count_chain_entries_after_head(item) <= 0)
            continue;
        {
            Entry1269 *entry = &g_weapon_l00_table[g_item_slot_to_record[item]];
            if ((g_help_entry_state[item] >> 5) < entry->limit || entry->limit <= 0)
                continue;
            if (item == 31 || item == 9 || item == 45) {
                gfx_set_screen_pair_run_effect(item, g_weapon_l00_table[g_item_slot_to_record[item]].value);
                continue;
            }
            if (g_hero.items[0].item_id == item) {
                if (!g_hero.grounded_frames)
                    continue;
                if (g_menu_choice_table[entry->index] != item)
                    continue;
                gfx_set_screen_pair_run_effect(item, entry->value);
                continue;
            }
        }
        if (flag_is_byte_set()) {
            Entry1269 *entry = &g_weapon_l00_table[g_item_slot_to_record[item]];
            if (!entry->exists)
                continue;
            if (unlocked(entry, item)) {
                if (owned(item)) {
                    menu_advance_chain_entry(item);
                    help_show_message_for_id(item);
                }
            }
        } else {
            menu_advance_chain_entry(item);
            help_show_message_for_id(item);
        }
    }

    if ((g_frame_l00_counter[0] & 127) || g_player_stats[0x7A])
        return;
    all_complete = 1;
    for (item = 0; item < 56; item++) {
        int exists = g_weapon_l00_table[g_item_slot_to_record[item]].exists;
        if (exists && item == 10)
            continue;
        if (exists && item == 9)
            continue;
        if (exists) {
            if (!g_item_owned_flags[item]) {
                all_complete = 0;
                break;
            }
            if (item == 14 || item == 12 || item == 17 || item == 18 || item == 53)
                continue;
            if (menu_count_chain_entries_after_head(item) <= 0)
                continue;
            if (!g_weapon_l00_table[g_item_slot_to_record[item]].state) {
                all_complete = 0;
                break;
            }
        }
    }
    if (all_complete && !g_player_stats[0x7A]) {
        g_player_stats[0x7A] = 1;
        snd_play_from_global_bank(1, 0, 0);
        value_set_entry_by_index(0x1233, -1);
        g_collection_progress_flag = 1;
    }
}
