#include "common.h"
#include "enums/text_id.h"
#include "units.h"
#include "enums/level.h"
#include "pvars/nanotech_upgrade.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "vector_math.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/ui.h"
#include "game/render.h"

/* The current level: read through $gp only from a branch delay slot, absolute elsewhere. */
extern s32 g_current_map_index __attribute__((section(".sdata")));

/* One done flag per slot. `sda` on an unsized array makes cc1 emit the `la` macro, so the
   `lui`/`addiu` pair stays together, as in retail. */
extern u8 g_collection_progress_flags[] __attribute__((sda));

extern u8 g_nanotech_upgrade_flag __attribute__((nosda));

extern unsigned short g_nanotech_upgrade_flag_2 __attribute__((nosda));

extern u8 *g_nanotech_upgrade_moby __attribute__((sda));

extern u8 *g_moby_list_head_l03 __attribute__((sda));

/* Four offsets of 16 bytes, addressed from $gp: declared as one float so cc1 keeps it small. */
extern f32 g_nanotech_offset_matrix __attribute__((sda));

extern f32 g_nanotech_pos_length __attribute__((sda));

extern f32 g_nanotech_drift_speed __attribute__((sda));

extern s32 g_nanotech_particle_size __attribute__((sda));

extern f32 g_nanotech_spin_rate __attribute__((sda));

extern f32 g_nanotech_spin_rates[3] __attribute__((sda));

extern f32 g_nanotech_bob_scale __attribute__((sda));

/* A three-state object: state 0 arms it (and on level 5 finds the entity of class 0xFBF),
   state 1 spins its four angles and throws four particles each frame until the player (or that
   entity on level 5) comes near, state 2 marks its slot done and removes it. */
/* Updates the Nanotech Upgrade pickup (moby class 4548). */
void nanotech_upgrade_update(Moby *moby) {
    NanotechUpgradeVars *vars = moby->pvars;
    f32 matrix[12];
    f32 dir[4];
    f32 pos[4];
    f32 (*src)[4];
    u8 *pos0;
    u8 *posPtr;
    u8 *posPtrCopy;
    Moby *scan;
    u8 *found;
    s32 lifetime;
    s32 i;
    f32 distance;

    switch (moby->state) {
    case 0:
        moby->state = NANOTECH_UPGRADE_WAITS;
        moby->command = 0;
        moby->scale = moby->pclass->scale * 1.1f;
        if (g_collection_progress_flags[vars->flag_index] == 1) {
            DeleteMoby(moby);
            return;
        }
        if (g_current_map_index == LEVEL_FELTZIN_SYSTEM && g_nanotech_upgrade_moby == 0 && (scan = g_moby_list_head_l03) != 0) {
            s32 id = MOBY_CLASS_EQUIPMENT_HOLDER;     /* in posPtr register: retail compares with `xor`, not `xori` */
            found = 0;
            do {
                if (scan->oclass == id)
                    found = scan;
                scan = scan->next;
            } while (scan != 0);
            g_nanotech_upgrade_moby = found;
        }
        moby_init_random_colors(moby);
        return;
    case NANOTECH_UPGRADE_WAITS:
        /* Retail keeps the position in two registers (the first test's and posPtr copy for the
           rest); with this unit's -fno-gcse the copy after the first call gives both. */
        posPtr = moby->position;
        moby->rot[2] = FastAddRotations(moby->rot[2], 0.03f);
        distance = fast_vec_dist(g_hero.motion.pos, posPtr);
        posPtrCopy = posPtr;
        if (distance < 1.5f)
            moby->state = NANOTECH_UPGRADE_IS_TAKEN;
        if (g_current_map_index == LEVEL_FELTZIN_SYSTEM && g_nanotech_upgrade_moby != 0) {
            if (fast_vec_dist(g_nanotech_upgrade_moby + 0x10, posPtrCopy) < 3.0f)
                moby->state = NANOTECH_UPGRADE_IS_TAKEN;
        }
        pos0 = posPtrCopy;
        vars->spin[0] = FastAddRotations(vars->spin[0], g_nanotech_spin_rate * DEG_PER_SEC(1));
        vars->spin[1] = FastAddRotations(vars->spin[1], g_nanotech_spin_rates[0] * DEG_PER_SEC(1));
        vars->spin[2] = FastAddRotations(vars->spin[2], g_nanotech_spin_rates[1] * DEG_PER_SEC(1));
        vars->spin[3] = FastAddRotations(vars->spin[3], g_nanotech_spin_rates[2] * DEG_PER_SEC(1));
        euler_rotation_basis(matrix, vars->spin);
        src = (f32 (*)[4])&g_nanotech_offset_matrix;
        i = 3;
        do {
            i--;
            lifetime = FloatToInt(math_random_signed_float_range(2.0f, 5.0f));
            matrix_mul_vec3(pos, src, matrix);
            src++;
            vec_scale_to_length(pos, pos, g_nanotech_pos_length);
            FastVecAdd(pos, pos, pos0);
            FastVecSub(dir, pos0, pos);
            vec_scale_to_length(dir, dir, g_nanotech_drift_speed * (1.0f / 60.0f));
            part_spawn_fading_drift(pos, dir, g_nanotech_particle_size, 0x804020, lifetime, 0, 0x6F,
                          math_random_float_range(0.07f, 0.12f) * 210000.0f, 42000.0f, 0.0f, 6);
        } while (i >= 0);
        moby->rot[0] = FastCos(vars->spin[3]) * g_nanotech_bob_scale;
        moby->rot[1] = FastSin(vars->spin[3]) * g_nanotech_bob_scale;
        gfx_draw_glow_ring_sprites(moby);
        return;
    case NANOTECH_UPGRADE_IS_TAKEN:
        g_collection_progress_flags[vars->flag_index] = 1;
        if (vars->flag_index == 0)
            g_nanotech_upgrade_flag = 1;
        if (g_nanotech_upgrade_flag_2 == 0)
            hud_queue_hint_message(TEXT_NANOTECH_BOOST_HELP, 0x88);
        DeleteMoby(moby);
        return;
    }
}
