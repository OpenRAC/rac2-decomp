#include "common.h"
#include "structs/path.h"
#include "structs/cuboid.h"
#include "structs/camera.h"
#include "pal_units.h"
#include "game/moby.h"
#include "game/math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/save.h"
#include "vector_math.h"
#include "game/audio.h"

#include "pvars/snivelak.h"
#include "structs/music.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "globals/camera_position_data.h"

/* The private data of the object, as far as this file uses it. */
typedef struct CleanUpVars {
    /* 0x00 */ u8 pad_00[0x188];
    /* 0x188 */ s32 unk_188;
    /* 0x18C */ s32 unk_18C;
    /* 0x190 */ s32 unk_190;
    /* 0x194 */ u8 pad_194[0xC];
    /* 0x1A0 */ s32 request_key;
    /* 0x1A4 */ u8 pad_1A4[0x4C];
    /* 0x1F0 */ s32 unk_1F0;
    /* 0x1F4 */ u8 pad_1F4[0x44];
    /* 0x238 */ s32 unk_238;
    /* 0x23C */ s32 unk_23C;
} CleanUpVars;

/* The private data of the object, as far as this file uses it. */
typedef struct SnivelakDebrisPieceVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ u8 pad_0C[0x14];
    /* 0x20 */ f32 spin[4];
    /* 0x30 */ s32 frames_left;
    /* 0x34 */ f32 unk_34;
} SnivelakDebrisPieceVars;

extern Cuboid *g_cuboids_l16[] __attribute__((sda));
extern u8 g_snivelak_boss_state;
extern Moby *g_moby_pool_start_l16[] __attribute__((sda));
extern int g_snivelak_anim_params[];
extern void STUB_printf(void *);

/* Asks the engine to load voice line idx, from the first table below 20 and the second from 20 up,
   unless a load is active or pending or that line is already the current one. The arms are written
   out: cross-jump merges their stores after allocation, which leaves them before the shared tail. */
void RequestVoiceLine_pal(Moby *moby, s32 idx)
{
    SnivelakVars *vars;

    vars = moby->pvars;
    if (g_music_state.secondary.handle == 0) {
        if (g_music_state.queued_secondary_track == -1 && idx != vars->last_voice_line) {
            if (idx < 20) {
                s32 line_key = *(s32 *)((u8 *)vars + (idx << 2) + 0x280);
                g_music_state.queued_volume = 0;
                g_music_state.queued_secondary_track = (line_key & 0x3FFF) + 0x7D0;
            } else {
                s32 line_key = *(s32 *)((u8 *)vars + ((idx - 20) << 2) + 0x2D0);
                g_music_state.queued_volume = 0;
                g_music_state.queued_secondary_track = (line_key & 0x3FFF) + 0x7D0;
            }
            STUB_printf(g_snivelak_anim_params);
            *(u8 *)((u8 *)vars + idx + 0x310) = 1;
            vars->voice_delay = 0x2EE;
            vars->last_voice_line = idx;
        }
    }
}

extern void RequestVoiceLine_pal(Moby *, s32);

/* Walks a rotating candidate index over the measured byte table until a free slot
   is found, arms it, and clears the whole window when none is. */
void snd_play_unplayed_voice_line_pal(Moby *moby, s32 start, s32 end)
{
    SnivelakVars *vars;
    s32 span;
    s32 i;
    s32 pick;

    vars = moby->pvars;
    if (end < start)
        return;
    span = end - start + 1;
    pick = math_random_int_below(span);
    for (i = 0; i < span; i++) {
        u8 *played = vars->speech_played;

        if (played[start + pick] == 0) {
            RequestVoiceLine_pal(moby, start + pick);
            return;
        }
        pick = (pick + 1) % span;
    }
    for (i = 0; i < span; i++)
        ((u8 *)vars)[0x310 + start + i] = 0;
    RequestVoiceLine_pal(moby, start + pick);
}

extern void part_start_record_effect_by_index_pal(s32, s32);
extern void snd_play_unplayed_voice_line_pal(Moby *, s32, s32);
extern void snivelak_clean_up_arena_mobys(u8 *);
extern void SetMobyAndGroupsEnabled(u8 *, s32);

/* Finishes the pending entry (its two saved vectors are copied back), then resets the
   level's handles. */
void snivelak_finish_boss_intro_state_pal(Moby *moby)
{
    SnivelakVars *vars;
    s32 offset;
    u8 *table;

    vars = moby->pvars;
    if (vars->was_hit != 0) {
        s32 h = vars->effect_id;
        s32 m = vars->effect_arg;

        vars->was_hit = 0;
        part_start_record_effect_by_index_pal(h, m);
        offset = vars->slot << 7;
        table = g_cuboids_l16[0];
        qcopy(moby->position, table + 0x30 + offset);
        qcopy(moby->rot, table + 0x70 + offset);
        script_queue_keyed_request(vars->request_key, -1);
    } else {
        script_queue_keyed_request(vars->request_key, vars->request);
    }
    g_snivelak_boss_state = 1;
    snivelak_clean_up_arena_mobys(moby);
    SetMobyAndGroupsEnabled(moby, 1);
    moby_switch(&g_moby_pool_start_l16[0][vars->linked_moby], 1);
    level_capture_checkpoint_state(g_cuboids_l16[0][vars->checkpoint_index].position,
                  g_cuboids_l16[0][vars->checkpoint_index].rotation);
    snd_play_unplayed_voice_line_pal(moby, 0, 2);
    MemcardSave(0, -1);
    moby_set_state(moby, SNIVELAK_WALKS, SNIVELAK_FIGHTS);
}

extern void moby_spin_group_entities(void *, float);

/* Cleans up the boss and its parts when the fight ends, then frees the object. */
void snivelak_clean_up_boss_and_free_pal(Moby *moby) {
    CleanUpVars *vars = moby->pvars;

    g_snivelak_boss_state = 2;
    moby_spin_group_entities(&g_moby_pool_start_l16[0][vars->unk_190], 0.0f);
    part_start_record_effect_by_index_pal(vars->unk_188, vars->unk_18C);
    level_capture_checkpoint_state(g_hero.motion.pos, g_hero.motion.rot);
    level_set_visited(0x11);
    if (vars->unk_1F0 != 0)
        DeleteMoby((void *)vars->unk_1F0);
    if (vars->unk_238 != 0)
        DeleteMoby((void *)vars->unk_238);
    if (vars->unk_23C != 0)
        DeleteMoby((void *)vars->unk_23C);
    script_queue_keyed_request(vars->request_key, -1);
    MemcardSave(0, -1);
    DeleteMoby(moby);
}

extern CameraSystem g_camera_l16;
extern char *part_spawn_blast_effect_moby_pal(void *, void *, void *, float);
extern int coll_sweep_from_object(void *, void *, s32, s32, s32, s32, float, float, float);
extern Moby *cam_moby_create_pal(void *, s32, s32, s32, void *, void *, void *, s32, float, float);

/* State 0: moves by the state's velocity and frees itself when the state's timer (+0x30)
   runs out, unless +0x31 is set. State 2: moves, lowers the velocity's third component by
   +0x34, turns its basis by the state's rotation and ages; on a collision record, or past
   90 frames when coll_test_point reports, it runs its impact effects toward g_camera_eye_l16,
   spawns six particles and frees itself. */
void debris_piece_update_l16_pal(Moby *moby)
{
    float spin[12];
    float toward[4];
    float velocity[4];
    SnivelakDebrisPieceVars *state;
    u8 *basis;
    u8 *angles;
    s32 hit;
    u32 old;
    u32 age;
    s32 i;
    s32 kind;
    float speed;
    float life;

    state = moby->pvars;
    switch (moby->state) {
    case 0:
        FastVecAdd(moby->position, moby->position, state);
        if (fast_dec_word_timer(&state->frames_left) && !moby->in_view)
            DeleteMoby(moby);
        break;
    case SNIVELAK_WALKS:
        FastVecAdd(moby->position, moby->position, state);
        basis = moby->rot_rows;
        state->unk_08 -= state->unk_34;
        quaternion_to_rotation_basis(state->spin, spin);
        multiply_matrix3x3(basis, spin, basis);
        hit = 0;
        if (moby_get_hit(moby, 0x10000, 0))
            hit = 1;
        age = moby->state_time;
        old = age++;
        moby->state_time = age;
        if (old > 75 && coll_test_point(moby->position, 0, moby, 1.0f))
            hit = 1;
        if (hit) {
            FastVecSub(toward, g_camera_l16.pos, moby->position);
            angles = moby->rot;
            vec_scale_to_length(toward, toward, 1.0f);
            part_spawn_blast_effect_moby_pal(moby, moby->position, toward, 0.0f);
            coll_sweep_from_object(moby, moby->position, 0x10001, 0, 1, 0, 4.0f, 20.0f, 2.0f);
            mat_get_euler_angles(basis, angles);
            for (i = 0; i < 6; i++) {
                vec_random_direction(velocity, 0.0f, PAL_SPEED(PER_SEC(20)));
                FastVecAdd(velocity, velocity, state);
                kind = moby->oclass;
                speed = math_random_float_range(180.0f, 720.0f);
                life = math_random_float_range(5.0f, 15.0f);
                cam_moby_create_pal(moby, 2, kind, i, moby->position, moby->rot, velocity, 255, speed, life);
            }
            DeleteMoby(moby);
        }
        break;
    }
}
