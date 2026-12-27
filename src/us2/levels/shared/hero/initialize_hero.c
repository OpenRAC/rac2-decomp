/* InitializeHero_us2, the USA v2.00 copy of InitializeHero: the same C, where rename hero_update_collection_progress becomes hero_update_collection_progress_us2. */
#include "common.h"
#include "globals/player_stats.h"
#include "structs/collision.h"
#include "moby_classes.h"
#include "enums/level.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/math.h"
#include "game/collision.h"
#include "game/hero.h"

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
extern int g_menu_choice_table[] __attribute__((sda));
extern PlayerStats g_player_stats __attribute__((sda));
extern unsigned char g_barlow_hint_inside_flag[] __attribute__((sda));
extern Moby *g_moby_pool_start_l00[] __attribute__((sda));
extern Moby *g_moby_pool_end_l00[] __attribute__((sda));
extern int g_spherical_world_l00[] __attribute__((sda));
extern CollisionHit g_collision_hit_l00;
extern VecQuad g_spherical_world_center_l00[] __attribute__((sda));
extern char g_hero_placement[];
extern HeroEase g_hero_joint_eases[];

extern void anim_start_object_at_frame(int, int);
extern void hero_update_collection_progress_us2(void);

/* Sets up the hero at level start: clears its state, finds the hero object and resets its aim, health and timers. */
void InitializeHero_us2(void)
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
            ((Moby *)g_hero.moby)->flags |= 2;
            g_hero.own_moby = ((Moby *)g_hero.moby);
            g_hero.motion.rot[2] = ((Moby *)g_hero.moby)->rot[2];
            qcopy(g_hero.motion.pos, &((Moby *)g_hero.moby)->position);
            hero_l00_update_ground_contact();
            update_hero_moby();
            anim_start_object_at_frame(0, 0);
            qcopy(&((Placement *)g_hero_placement)->pos, g_hero.motion.pos);
            qcopy(&((Placement *)g_hero_placement)->rot, g_hero.motion.rot);
            break;
        }
    }
    if (g_current_map_index_word[0] == LEVEL_OOZLA || g_current_map_index_word[0] == LEVEL_TABORA)
        (*(unsigned char *)((char *)((Moby *)g_hero.moby) + 0x7E)) |= 1;
    ((Moby *)g_hero.moby)->lod_dist = 0xFF;
    if (g_menu_choice_table[0] == 0)
        g_menu_choice_table[0] = 30;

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
    if (*(int *)g_player_stats.unk_000 == 0)
        hero_update_collection_progress_us2();
    g_hero.health.vehicle_mode_hp = 4;
    g_hero.health.hp = *(int *)g_player_stats.unk_000;
    g_hero.health.saved_hp = g_hero.health.hp;
    g_hero.idle_look_timer = math_random_int_range(180, 300);
    g_hero.idle_look_ease_rate = 0.007f;
    g_hero.idle_look_damping = 0.3f;
    g_hero.height_probe_pitch = 0.97f;
    if (g_spherical_world_l00[0] != 0)
        qcopy(g_hero.motion.gravity_point, g_spherical_world_center_l00);
    g_hero.beam_hit = 0;
    if (g_barlow_hint_inside_flag[0] == 0)
        g_hero.pack_disabled = 1;
}

/* Incomplete sda array: retail clears this word as `lui $at; sw` (compiler-notes.md). */
/* walks one loaded entry of an owner's list and hands it to the vector routine when the
   tag bits are set, else to the count-driven copy, then polls and returns the caller's
   handle */
