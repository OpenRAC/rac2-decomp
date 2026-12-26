#include "common.h"
#include "structs/hero.h"

extern int ref_L00_002A3B80_00;

/* Returns a stored level setting value. */
int level_get_setting_value(void)
{
    return ref_L00_002A3B80_00;
}

/* func_L00_002A3B88 is defined in L00_002A3B88-g8.c: its declarations of g_hero and
   D_001A7398 conflict with this file's. */

typedef int Quad __attribute__((mode(TI)));
typedef union { Quad q; float f[4]; } Vector;
typedef struct {
    char pad0[0x10];
    Vector pos;             /* 0x10 */
    char pad20[0x14];
    unsigned short flags;   /* 0x34 */
    char pad36[0x2C];
    unsigned char b62;      /* 0x62 */
    char pad63[0x1B];
    unsigned char b7E;      /* 0x7E */
    char pad7F[0x2B];
    short oclass;           /* 0xAA */
    char padAC[0x14];
    Vector basis;           /* 0xC0 */
    char padD0[0x10];
    Vector fwd;             /* 0xE0 */
    Vector axis;            /* 0xF0 */
} Moby;
typedef union {
    unsigned char b[0x2540];
    unsigned short h[0x12A0];
    int i[0x950];
    float f[0x950];
    Moby *m[0x950];
    Quad q[0x254];
} HeroStateView;
typedef struct { Vector pos, rot; } Placement;
typedef struct {
    char pad0;
    unsigned char attached; /* 0x01 */
    char pad2[0x3E];
    Vector rot;             /* 0x40 */
    Vector rot_vel;         /* 0x50 */
    Vector rot_target;      /* 0x60 */
    Vector pos;             /* 0x70 */
    Vector pos_vel;         /* 0x80 */
    Vector pos_target;      /* 0x90 */
    char padA0[0x10];
} Record;

extern int g_current_map_index_word[] __attribute__((sda));
extern int g_menu_choice_table[] __attribute__((sda));
extern int g_player_stats[] __attribute__((sda));
extern unsigned char g_barlow_hint_inside_flag[] __attribute__((sda));
extern Moby *g_moby_array_base[] __attribute__((sda));
extern Moby *g_moby_array_end_sentinel[] __attribute__((sda));
extern int g_hero_locked_flag[] __attribute__((sda));
extern Quad g_hero_l00_position;
extern Quad g_camera_offset_vector[] __attribute__((sda));
extern char g_hero_placement[];
extern Record g_hero_item_attach_records[];

extern void FastMemSet(void *, int, int);
extern void euler_rotation_basis(void *, void *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern int CollLine(void *, void *, int, void *, int);
extern void vec_clear_128(void *);
extern void hero_l00_update_ground_contact(void);
extern void update_hero_moby(void);
extern void anim_start_object_at_frame(int, int);
extern void hero_update_collection_progress(void);
extern int math_random_int_range(int, int);


/* Sets up the hero at level start: clears its state, finds the hero object and resets its aim, health and timers. */
void InitializeHero(void)
{
    int saved[7];
    Vector near, far;
    Moby *actor;
    int i;

    for (i = 0; i < 7; i++)
        saved[i] = ((HeroStateView *)&g_hero)->i[0x1248 / 4 + i * 0x14];
    FastMemSet(&g_hero, 0, 0x2540);
    for (i = 0; i < 7; i++)
        saved[i] = ((HeroStateView *)&g_hero)->i[0x1248 / 4 + i * 0x14];

    for (i = 0; &g_moby_array_base[0][i] < g_moby_array_end_sentinel[0]; i++) {
        actor = &g_moby_array_base[0][i];
        if (actor->oclass == 0) {
            ((Moby *)g_hero.moby) = actor;
            euler_rotation_basis(&actor->basis, &actor->axis);
            vec_scale_to_length(&far, &((Moby *)g_hero.moby)->fwd, -3.0f);
            vec_scale_to_length(&near, &((Moby *)g_hero.moby)->fwd, 1.0f);
            FastVecAdd(&near, &near, g_hero.motion.pos);
            FastVecAdd(&far, &far, g_hero.motion.pos);
            if (CollLine(&near, &far, 2, ((Moby *)g_hero.moby), 0) != 0)
                qcopy(g_hero.motion.pos, &g_hero_l00_position);
            ((Moby *)g_hero.moby)->flags |= 2;
            g_hero.own_moby = ((Moby *)g_hero.moby);
            g_hero.motion.rot[2] = ((Moby *)g_hero.moby)->axis.f[2];
            qcopy(g_hero.motion.pos, &((Moby *)g_hero.moby)->pos);
            hero_l00_update_ground_contact();
            update_hero_moby();
            anim_start_object_at_frame(0, 0);
            qcopy(&((Placement *)g_hero_placement)->pos, g_hero.motion.pos);
            qcopy(&((Placement *)g_hero_placement)->rot, g_hero.motion.rot);
            break;
        }
    }
    if (g_current_map_index_word[0] == 1 || g_current_map_index_word[0] == 8)
        ((Moby *)g_hero.moby)->b7E |= 1;
    ((Moby *)g_hero.moby)->b62 = 0xFF;
    if (g_menu_choice_table[0] == 0)
        g_menu_choice_table[0] = 30;

    for (i = 0; i < 40; i++) {
        g_hero_item_attach_records[i].attached = 0;
        vec_clear_128(&g_hero_item_attach_records[i].rot_target);
        vec_clear_128(&g_hero_item_attach_records[i].rot);
        vec_clear_128(&g_hero_item_attach_records[i].rot_vel);
        vec_clear_128(&g_hero_item_attach_records[i].pos_target);
        vec_clear_128(&g_hero_item_attach_records[i].pos);
        vec_clear_128(&g_hero_item_attach_records[i].pos_vel);
    }
    for (i = 0; i < 9; i++)
        ((HeroStateView *)&g_hero)->i[0x242C / 4 + i] = -1;
    g_hero.reach_distance = 2.125f;
    g_hero.reach_height = 1.25f;
    if (g_player_stats[0] == 0)
        hero_update_collection_progress();
    g_hero.health.vehicle_mode_hp = 4;
    g_hero.health.hp = g_player_stats[0];
    g_hero.health.saved_hp = *(unsigned short *)&g_hero.health.hp;
    g_hero.idle_look_timer = math_random_int_range(180, 300);
    g_hero.idle_look_ease_rate = 0.007f;
    g_hero.idle_look_damping = 0.3f;
    g_hero.height_probe_pitch = 0.97f;
    if (g_hero_locked_flag[0] != 0)
        qcopy(g_hero.motion.gravity_point, g_camera_offset_vector);
    g_hero.beam_hit = 0;
    if (g_barlow_hint_inside_flag[0] == 0)
        g_hero.pack_disabled = 1;
}

extern int g_current_map_index;
extern void hero_clear_queued_anim(void);
extern int hero_l00_set_move_state(int, int);
extern void trail_reset_slots(void);
/* Incomplete sda array: retail clears this word as `lui $at; sw` (compiler-notes.md). */
extern int g_hero_aim_speed_start[] __attribute__((sda));

/* Sets the hero's starting aim, speed and camera values when a level begins. */
void hero_reset_start_aim_speed(void)
{
    Hero *base = &g_hero;

    base->capsule_radius = 0.45f;
    base->capsule_top = 0.8f;
    base->capsule_bottom = 0.7f;
    base->capsule_top_target = 0.8f;
    base->capsule_bottom_target = 0.7f;
    base->vent_updraft = g_current_map_index == 0x1A;
    g_hero_aim_speed_start[0] = 0;
    base->state.current = HERO_STATE_IDLE;
    base->anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    hero_l00_set_move_state(HERO_STATE_IDLE, 1);
    trail_reset_slots();
}

extern void func_002A1130(void *a0, int a1, int a2, int a3);

extern void FastMemCopy(int a0, int a1, int a2);

extern void FlushCache(int a0);

/* walks one loaded entry of an owner's list and hands it to the vector routine when the
   tag bits are set, else to the count-driven copy, then polls and returns the caller's
   handle */
int anim_copy_entry_data(char *source, int row_index, int entry_index, int dest)
{
    char *owner = *(char **)(source + 0x24);
    char **rows = (char **)(owner + 0x48);
    char *row = rows[row_index];
    int *words = (int *)(row + 0x1C);
    int entry = words[entry_index];

    if (entry & 0xF0000000)
        func_002A1130(row + 0x1C + (*(unsigned char *)(row + 0x10) << 2) - -(*(unsigned char *)(row + 0x13) << 2), entry, dest, *(unsigned char *)(owner + 8));
    else
        FastMemCopy(dest, entry, (*(short *)(entry + 6) + 1) << 4);
    FlushCache(0);
    return dest;
}
