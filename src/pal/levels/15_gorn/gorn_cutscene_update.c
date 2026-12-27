#include "common.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "vector_math.h"
#include "game/hero.h"
#include "game/math.h"
#include "game/audio.h"
#include "game/text.h"
#include "game/save.h"
#include "game/collision.h"
/* gorn_cutscene_update_pal, the PAL copy of gorn_cutscene_update: the same C, where the timers scale
   to 50 Hz (30 to 25, 60 to 50, 10 to 8), the first frame also frees the two objects in
   g_gate_first_l15 and g_gate_second_l15, the distance step runs along +0xC0 rather than +0xA0, and
   the hand-back makes one more moby_mark_flag_and_append_to_list(0x10) call.

   Gorn's cutscene controller. On the first frame it starts the scene and
   wakes every 0x1211 object, then, once the timer runs out, it builds the camera from the
   object g_moby_pool_start_l15 points at (a ray towards it, the distance halved or pulled to -32, a
   basis from the facing and the up vector) and later hands control back.

   The camera position is taken $gp-relative (an SDATA view) but its z is read and written
   absolutely (MACRO_ADDR), g_player_view_mode_l15 is NOT_SDA, and the basis w components are one
   chained `= 0.0f` in the order 0, 1, 2 (retail stores a float zero with swc1).

   MemcardSave returns int, as its definition in src/game/save/memcard_save.c does and as
   aranos_launch_update.c tests. With the value-returning call, local-alloc gives the counter
   decrement after it retail's registers (the table pointer in $v0, the counter in $v1); a
   void declaration swaps them. */

#include "moby_classes.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "structs/collision.h"

/* The private data of the object, as far as this file uses it. */
typedef struct GornControllerVars {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ u8 pad_24[0x4];
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ u8 pad_2C[0x40];
    /* 0x6C */ s32 timer;
} GornControllerVars;

typedef float Vector[4] __attribute__((aligned(16)));

extern int g_mission_initialized_l15 __attribute__((sda));
extern int g_feltzin_challenge_data_l15 __attribute__((sda));
extern int g_gorn_cutscene_started_flag __attribute__((sda));
extern int g_gorn_cutscene_active_flag __attribute__((sda));
extern int g_gorn_message_counter __attribute__((sda));
extern char *g_gate_first_l15 __attribute__((sda));
extern char *g_gate_second_l15 __attribute__((sda));
extern float g_cutscene_l15_camera_rotation[4] SDATA(D_L15_001B1540);
/* Retail takes the camera position's address $gp-relative and reaches its z absolutely. */
extern float g_cutscene_camera_pos[4] MACRO_ADDR;
extern float camera_pos[4] SDATA(D_L15_001B1550);
extern int g_player_view_mode_l15 NOT_SDA;
extern int g_level_frame_count_l15;
extern Moby *g_moby_pool_start_l15;
extern CollisionHit g_collision_hit_l15;

extern void entry_spawn_list_objects_with_flag_pal(u8 *a0, s32 a1);
extern void ship_start_transition_pal(void *, void *, int);
extern void snd_clamp_copy_volumes(void);
extern void gorn_finish_challenge_stage_pal(void *, int);

void gorn_cutscene_update_pal(Moby *self)
{
    Vector step;
    Vector ahead;
    Vec4 up;
    Vector basis[3];
    GornControllerVars *vars = self->pvars;

    if (g_mission_initialized_l15 == 0) {
        u8 **list;
        int i, count;

        g_player_view_mode_l15 = 0;
        g_mission_initialized_l15 = 1;
        music_Unpause();
        entry_init_all_registered();
        hero_set_state_value_a(0);
        vars->timer = 25;
        list = level_get_object_list();
        count = level_get_saved_value();
        for (i = 0; i < count; i++) {
            if (*(short *)(list[i] + 0xAA) == 0x1211)
                entry_spawn_list_objects_with_flag_pal(list[i], 1);
        }
        if (g_gate_first_l15 != 0) {
            DeleteMoby(g_gate_first_l15);
            g_gate_first_l15 = 0;
        }
        if (g_gate_second_l15 != 0) {
            DeleteMoby(g_gate_second_l15);
            g_gate_second_l15 = 0;
        }
    }
    if (group_count_alive(level_find_object_by_class_id(MOBY_CLASS_GORN_SHIP)) != 0)
        return;
    if (g_level_frame_count_l15 < 6)
        return;
    if (g_gorn_cutscene_started_flag == 0) {
        Moby *obj;
        u8 *pos;
        float dist;

        if (fast_dec_word_timer(&vars->timer) == 0)
            return;
        vars->timer = 50;
        effect_remove_family_mobys();
        obj = &g_moby_pool_start_l15[vars->unk_20];
        pos = obj->position;
        qcopy(camera_pos, pos);
        vec_scale_to_length(step, &obj->rot_rows[0][0], 196.0f);
        dist = 25.0f;
        FastVecAdd(ahead, pos, step);
        if (CollLine(pos, ahead, 0, obj, 0) != 0) {

            if ((u8 *)g_collision_hit_l15.moby != 0 && *(short *)((u8 *)g_collision_hit_l15.moby + 0xAA) == 0x1211)
                dist = fast_vec_dist(g_collision_hit_l15.point.f, pos);
        }
        if (dist < 16.0f)
            dist = -32.0f;
        else
            dist = dist * 0.5f;
        vec_scale_to_length(step, &obj->rot_rows[0][0], dist);
        FastVecAdd(camera_pos, camera_pos, step);
        g_cutscene_camera_pos[2] -= 16.0f;
        up.q = 0;
        up.f[2] = 1.0f;
        qcopy(basis[0], &obj->rot_rows[0][0]);
        qcopy(basis[2], up.f);
        FastVecCross(basis[1], basis[0], basis[2]);
        basis[0][3] = basis[1][3] = basis[2][3] = 0.0f;
        mat_get_euler_angles(basis, g_cutscene_l15_camera_rotation);
        ship_start_transition_pal(camera_pos, g_cutscene_l15_camera_rotation, 300);
        self->state = 3;
        g_gorn_cutscene_started_flag = 1;
    } else if (g_gorn_cutscene_active_flag != 0) {
        if (fast_dec_word_timer(&vars->timer) == 0)
            return;
        vars->timer = 8;
        moby_mark_flag_and_append_to_list(0x10);
        g_feltzin_challenge_data_l15++;
        snd_clamp_copy_volumes();
        MemcardSave(0, -1);
        g_feltzin_challenge_data_l15--;
        moby_set_flag_bit(&g_moby_pool_start_l15[*(int *)((u8 *)vars + 0x28)], 1);
        g_gorn_message_counter = 0;
        g_gorn_cutscene_active_flag = 0;
        hero_set_state_value_c(1);
        moby_mark_flag_and_append_to_list(0x10);
    } else if (fast_dec_word_timer(&vars->timer) != 0) {
        entry_init_all_registered();
        gorn_finish_challenge_stage_pal(self, 0);
    }
}
