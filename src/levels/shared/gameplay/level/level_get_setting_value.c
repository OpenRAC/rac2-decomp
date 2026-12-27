#include "common.h"
#include "enums/item_id.h"
#include "globals/player_stats.h"
#include "structs/collision.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/hero.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/moby.h"
#include "game/animation.h"

extern int g_slow_frame_state;

/* Returns the slow frame state: 0 means that the game runs at full speed. */
int level_get_slow_frame_state(void)
{
    return g_slow_frame_state;
}

typedef union {
    unsigned char b[0x2540];
    unsigned short h[0x12A0];
    int i[0x950];
    float f[0x950];
    Moby *m[0x950];
    VecQuad q[0x254];
} HeroStateView;
typedef struct { Vec4 pos, rot; } Placement;

extern int g_current_map_index_word[] __attribute__((sda));
extern int g_chosen_items[] __attribute__((sda));
extern PlayerStats g_player_stats __attribute__((sda));
extern unsigned char g_has_heli_pack[] __attribute__((sda));
extern Moby *g_moby_pool_start_l00[] __attribute__((sda));
extern Moby *g_moby_pool_end_l00[] __attribute__((sda));
extern int g_spherical_world_l00[] __attribute__((sda));
extern CollisionHit g_collision_hit_l00;
extern VecQuad g_spherical_world_center_l00[] __attribute__((sda));
extern char g_hero_placement[];
extern HeroEase g_hero_joint_eases[];

/* Sets up the hero at level start: clears its state, finds the hero object and resets its aim, health and timers. */
void InitializeHero(void)
{
    int saved[7];
    Vec4 near, far;
    Moby *actor;
    int i;

    for (i = 0; i < 7; i++)
        saved[i] = ((HeroStateView *)&g_hero)->i[0x1248 / 4 + i * 0x14];
    FastMemSet(&g_hero, 0, 0x2540);
    for (i = 0; i < 7; i++)
        saved[i] = ((HeroStateView *)&g_hero)->i[0x1248 / 4 + i * 0x14];

    for (i = 0; &g_moby_pool_start_l00[0][i] < g_moby_pool_end_l00[0]; i++) {
        actor = &g_moby_pool_start_l00[0][i];
        if (actor->oclass == MOBY_CLASS_RATCHET) {
            ((Moby *)g_hero.moby) = actor;
            euler_rotation_basis(actor->rot_rows, actor->rot);
            vec_scale_to_length(&far, &((Moby *)g_hero.moby)->rot_rows[2], -3.0f);
            vec_scale_to_length(&near, &((Moby *)g_hero.moby)->rot_rows[2], 1.0f);
            FastVecAdd(&near, &near, g_hero.motion.pos);
            FastVecAdd(&far, &far, g_hero.motion.pos);
            if (CollLine(&near, &far, 2, ((Moby *)g_hero.moby), 0) != 0)
                qcopy(g_hero.motion.pos, &g_collision_hit_l00.point.q);
            ((Moby *)g_hero.moby)->flags |= MOBY_NO_UPDATE;
            g_hero.own_moby = ((Moby *)g_hero.moby);
            g_hero.motion.rot[2] = ((Moby *)g_hero.moby)->rot[2];
            qcopy(g_hero.motion.pos, &((Moby *)g_hero.moby)->position);
            hero_update_ground_contact_l00();
            update_hero_moby();
            anim_start_object_at_frame(0, 0);
            qcopy(&((Placement *)g_hero_placement)->pos, g_hero.motion.pos);
            qcopy(&((Placement *)g_hero_placement)->rot, g_hero.motion.rot);
            break;
        }
    }
    if (g_current_map_index_word[0] == LEVEL_OOZLA || g_current_map_index_word[0] == LEVEL_TABORA)
        (((Moby *)g_hero.moby)->unk_7E) |= 1;
    ((Moby *)g_hero.moby)->lod_dist = 0xFF;
    if (g_chosen_items[0] == 0)
        g_chosen_items[0] = ITEM_LANCER;

    for (i = 0; i < 40; i++) {
        g_hero_joint_eases[i].attached = 0;
        vec_clear_128(&g_hero_joint_eases[i].rot_target);
        vec_clear_128(&g_hero_joint_eases[i].rot);
        vec_clear_128(&g_hero_joint_eases[i].rot_vel);
        vec_clear_128(&g_hero_joint_eases[i].pos_target);
        vec_clear_128(&g_hero_joint_eases[i].pos);
        vec_clear_128(&g_hero_joint_eases[i].pos_vel);
    }
    for (i = 0; i < 9; i++)
        g_hero.sound_slots[i] = -1;
    g_hero.reach_distance = 2.125f;
    g_hero.reach_height = 1.25f;
    if (g_player_stats.max_health == 0)
        hero_update_collection_progress();
    g_hero.health.vehicle_mode_hp = 4;
    g_hero.health.hp = g_player_stats.max_health;
    g_hero.health.saved_hp = g_hero.health.hp;
    g_hero.idle_look_timer = math_random_int_range(180, 300);
    g_hero.idle_look_ease_rate = 0.007f;
    g_hero.idle_look_damping = 0.3f;
    g_hero.height_probe_pitch = 0.97f;
    if (g_spherical_world_l00[0] != 0)
        qcopy(g_hero.motion.gravity_point, g_spherical_world_center_l00);
    g_hero.beam_hit = 0;
    if (g_has_heli_pack[0] == 0)
        g_hero.pack_disabled = 1;
}

extern int g_current_map_index;
/* Incomplete sda array: retail clears this word as `lui $at; sw` (compiler-notes.md). */
extern int g_chosen_head_item[] __attribute__((sda));

/* Sets the hero's starting aim, speed and camera values when a level begins. */
void hero_reset_to_idle(void)
{

    g_hero.capsule_radius = 0.45f;
    g_hero.capsule_top = 0.8f;
    g_hero.capsule_bottom = 0.7f;
    g_hero.capsule_top_target = 0.8f;
    g_hero.capsule_bottom_target = 0.7f;
    g_hero.vent_updraft = g_current_map_index == LEVEL_JAMMING_ARRAY;
    g_chosen_head_item[0] = 0;
    g_hero.state.current = HERO_STATE_IDLE;
    g_hero.anim_frame_rate = 1.0f;
    hero_clear_queued_anim();
    hero_set_move_state_l00(HERO_STATE_IDLE, 1);
    trail_reset_slots();
}

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ u8 unk_10;
    /* 0x11 */ u8 pad_11[0x2];
    /* 0x13 */ u8 unk_13;
} AnimCopyEntryDataRow;

/* walks one loaded entry of an owner's list and hands it to the vector routine when the
   tag bits are set, else to the count-driven copy, then polls and returns the caller's
   handle */
int anim_copy_entry_data(Moby *source, int row_index, int entry_index, void *dest)
{
    MobyClass *owner = source->pclass;
    char **rows = owner->seqs;
    AnimCopyEntryDataRow *row = rows[row_index];
    int *words = (int *)((u8 *)row + 0x1C);
    int entry = words[entry_index];

    if (entry & 0xF0000000)
        evaluate_moby_anim_pose((u8 *)row + 0x1C + (row->unk_10 << 2) - -(row->unk_13 << 2), entry, dest, owner->joint_count);
    else
        FastMemCopy(dest, entry, (*(short *)(entry + 6) + 1) << 4);
    FlushCache(0);
    return dest;
}
