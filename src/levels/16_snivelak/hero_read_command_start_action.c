#include "include_asm.h"
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef int Quad __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } Vec __attribute__((aligned(16)));

/* Collision query output; the push-out loop reads position, normal and point. */
typedef struct {
    unsigned char pad_0[0x8];
    void *moby;
    unsigned char pad_c[0x4];
    Quad point;
    Quad position;
    Quad normal;
} CollisionView;

extern unsigned char g_coll_view_buffer[];
#define HIT ((CollisionView *)D_L16_001BFF50)

/* Field names follow RAC1's hero collision step (hero_collision.c). */
typedef struct {
    unsigned char pad_0[0x20];
    Vec basis;
    unsigned char pad_30[0x50];
    Quad position;
    unsigned char pad_90[0x156];
    short locked;
    unsigned char pad_1e8[0x8];
    short collision_off_frames;
    unsigned char pad_1f2[0x26];
    short timer;
    unsigned char pad_21a[0x16];
    Quad wall_contact_normal;
    Quad wall_contact_point;
    float capsule_top;
    float capsule_bottom;
    unsigned char pad_258[0xc];
    float capsule_radius;
    unsigned char pad_268[0x4];
    void *coll_hit_moby;
    unsigned char pad_270[0x17];
    unsigned char wall_hit;
    unsigned char pad_288[0x38];
    Vec up;
    unsigned char pad_2d0[0x1fc0];
    char *moby;
    unsigned char pad_2294[0x8];
    int control_mode;
    unsigned char pad_22a0[0x14];
    unsigned char state;
    unsigned char pad_22b5[0xe];
    unsigned char gravity_mode;
    unsigned char pad_22c4[0x23a];
    short path_constrain_pending;
} PlayerView;

extern PlayerView D_00189E20_view __asm__("D_00189E20");   /* the player record, as func_L16_002B59A0 reads it */
extern int g_hero_l16_block_flag __attribute__((sda));

extern void vec_clear_128(void *);
extern void hero_check_timed_condition(void);
extern float FastVecDot(void *, void *);
extern void matrix_mul_vec3(void *, void *, void *);
extern void cam_offset_point_in_view_space(Quad *, Quad *, float);
extern void hero_build_relative_point(float *, int, float, float, float);
extern void FastVecAdd(void *, void *, void *);
extern int coll_test_point(float, void *, int, void *);
extern int func_L00_002E0200(float, void *, int, void *, float);
extern int coll_process_triangles(void *, float);
extern void FastVecSub(void *, void *, void *);
extern float FastVecLength(void *);
extern void vec_scale_to_length(void *, void *, float);

typedef int Quadword __attribute__((mode(TI)));

extern int g_current_map_index __attribute__((sda));
extern int g_hero_special_enter_flag __attribute__((sda));
extern u8 g_hero_input_enabled __attribute__((sda));
extern void FastMemZero16(void *, int);
extern float math_fabs(float);
extern int hero_l16_set_move_state(int, int);

/* Same body as func_L11_002C51D0, with this function's own callees. */
/* Reads the controller command for the player and starts the attack, jump or hover state it asks for. */
void hero_read_command_start_action(void)
{
    short command = g_hero.ground_type;
    u8 saved = g_hero.ground_sound_class;
    int active;

    FastMemZero16((short *)&g_hero.ground_type, 16);
    g_hero.ground_type = command;
    g_hero.ground_sound_class = saved;
    g_hero.wading = 0;
    g_hero.magnet_mode = 0;
    if (g_hero.tilt_disabled) return;
    active = 0;
    if (g_hero.grounded_frames || (g_hero.state.current == HERO_STATE_CHARGE_BOOTS && g_hero.ground_distance < 0.4f)) active = 1;
    if (command == -1) return;
    if (command == GROUND_MAGNET && !g_hero.grab_lockout &&
        (!g_hero.frames_off_ground || g_hero.ground_distance < 2.5f)) {
        g_hero.on_magnet_ground = 1;
        if (!g_hero.vehicle_mode && g_hero_input_enabled) g_hero.magnet_mode = 1;
    }
    if (command == GROUND_QUICKSAND) g_hero.on_quicksand = 1;
    if (command == GROUND_DEADLY) g_hero.on_deadly_ground = 1;
    if (command == GROUND_BURNING) g_hero.on_burning_ground = 1;
    if (command == GROUND_SLIPPERY) g_hero.on_slip_ground = 1;
    if (command == GROUND_SLIPPERY_NO_LEDGE) g_hero.on_slip_ground = 1;
    if (g_hero.on_burning_ground) {
        if (g_hero.on_burning_ground && active &&
            (g_hero.state.current != HERO_STATE_BURN_JUMP || g_hero.past_jump_apex)) {
            if (g_hero.health.hp) { hero_l16_set_move_state(HERO_STATE_BURN_JUMP,1); return; }
            if (g_current_map_index == 2 && g_hero_special_enter_flag) { hero_l16_set_move_state(HERO_STATE_ELECTRIC_DEATH,1); return; }
            if (*(int *)(((u8 *)g_hero.moby->pclass) + 0x1f0)) { hero_l16_set_move_state(HERO_STATE_BURN_DEATH,1); return; }
            hero_l16_set_move_state(HERO_STATE_DYING,1); return;
        }
    }
    if (g_hero.on_quicksand && g_hero.state.current != HERO_STATE_QUICKSAND_STUCK && g_hero.state.current != HERO_STATE_DEADLY_GROUND_SINK &&
        math_fabs(g_hero.sink_surface_z-(g_hero.motion.pos[2]+0.25f)) < 1.0f &&
        g_hero.sink_surface_z-g_hero.motion.pos[2] > 0.0f &&
        (g_hero.state.current != HERO_STATE_QUICKSAND_JUMP || g_hero.past_jump_apex) &&
        (g_hero.motion.displacement[2] < 0.0f || g_hero.state.current == HERO_STATE_CHARGE_BOOTS)) {
        if (!g_hero.health.hp) { hero_l16_set_move_state(HERO_STATE_DEADLY_GROUND_SINK,1); return; }
        hero_l16_set_move_state(HERO_STATE_QUICKSAND_STUCK,1); return;
    }
    if (!g_hero.on_deadly_ground || g_hero.state.current == HERO_STATE_DEADLY_GROUND_SINK || g_hero.state.current == HERO_STATE_FATAL_FALL) return;
    if (!(math_fabs(g_hero.sink_surface_z-(g_hero.motion.pos[2]+0.25f)) < 1.0f)) return;
    if (!(g_hero.sink_surface_z-g_hero.motion.pos[2] > 0.0f)) return;
    if (!(g_hero.motion.displacement[2] < 0.0f) && g_hero.state.current != HERO_STATE_CHARGE_BOOTS) return;
    if (g_current_map_index == 13) {
        hero_l16_set_move_state(HERO_STATE_FATAL_FALL, 1);
        return;
    }
    hero_l16_set_move_state(HERO_STATE_DEADLY_GROUND_SINK, 1);
}


/* Moves the player out of walls and floors after a step; returns -1 if it was pushed far, 1 otherwise. */
int hero_l16_push_out_of_collision(int mode)
{
    Vec previous;
    Vec offset, displacement;
    float extent;
    int facingUp, iteration, hit;

    if ((&D_00189E20_view)->collision_off_frames) return 1;
    qcopy(&previous, &(&D_00189E20_view)->position);
    vec_clear_128(&offset);
    if ((&D_00189E20_view)->path_constrain_pending) {
        hero_check_timed_condition();
        (&D_00189E20_view)->path_constrain_pending = 0;
    }
    facingUp = 0;
    if (FastVecDot(&(&D_00189E20_view)->basis, &(&D_00189E20_view)->up) > -0.92f) facingUp = 1;
    switch ((&D_00189E20_view)->control_mode) {
    case 17:
        break;
    case 15:
        vec_clear_128(&offset);
        offset.z = 0.8f;
        matrix_mul_vec3(&offset, &offset, (&D_00189E20_view)->moby + 0xc0);
        break;
    default:
        if ((&D_00189E20_view)->gravity_mode || (&D_00189E20_view)->timer || facingUp) {
            if ((&D_00189E20_view)->state == 2) {
                cam_offset_point_in_view_space((Quad *)&offset, (Quad *)&offset, 5.0f);
            } else if ((&D_00189E20_view)->gravity_mode == 1 || (&D_00189E20_view)->timer) {
                hero_build_relative_point(&offset.x, 0, 0.0f, 0.0f, 0.6f);
            } else if (g_hero_l16_block_flag) {
                cam_offset_point_in_view_space((Quad *)&offset, (Quad *)&offset, 0.77f);
            } else {
                hero_build_relative_point(&offset.x, 0, 0.0f, 0.0f, (&D_00189E20_view)->capsule_bottom);
            }
        } else {
            offset.z = (&D_00189E20_view)->capsule_bottom;
        }
        break;
    }
    FastVecAdd(&(&D_00189E20_view)->position, &(&D_00189E20_view)->position, &offset);
    for (iteration = 0; iteration < 8; ++iteration) {
        if ((&D_00189E20_view)->control_mode == 15) {
            if (!coll_test_point(0.45f, &(&D_00189E20_view)->position, 0x324, (&D_00189E20_view)->moby)) break;
        } else {
            PlayerView *player = (&D_00189E20_view);
            if (player->gravity_mode || facingUp) {
                hit = coll_test_point(player->capsule_radius, &player->position, 0x324, player->moby);
                if (!player->locked)
                    hit |= coll_process_triangles(&player->position, player->capsule_radius);
                if (!hit) break;
            } else {
                extent = player->capsule_top - player->capsule_bottom;
                if (extent < 0.05f) extent = 0.05f;
                hit = func_L00_002E0200(player->capsule_radius, &player->position, 0x324,
                                        player->moby, extent);
                if (!player->locked)
                    hit |= coll_process_triangles(&player->position, player->capsule_radius);
                if (!hit) break;
            }
        }
        qcopy(&(&D_00189E20_view)->position, &HIT->position);
        qcopy(&(&D_00189E20_view)->wall_contact_normal, &HIT->normal);
        qcopy(&(&D_00189E20_view)->wall_contact_point, &HIT->point);
        (&D_00189E20_view)->wall_hit = 1;
        (&D_00189E20_view)->coll_hit_moby = HIT->moby;
    }
    FastVecSub(&(&D_00189E20_view)->position, &(&D_00189E20_view)->position, &offset);
    FastVecSub(&displacement, &(&D_00189E20_view)->position, &previous);
    if (FastVecLength(&displacement) > (&D_00189E20_view)->capsule_radius * 1.5f) {
        if (mode == 15) {
            if (displacement.x > 512.0f) displacement.x = 512.0f;
            else if (displacement.x < -512.0f) displacement.x = -512.0f;
            if (displacement.y > 512.0f) displacement.y = 512.0f;
            else if (displacement.y < -512.0f) displacement.y = -512.0f;
            if (displacement.z > 512.0f) displacement.z = 512.0f;
            else if (displacement.z < -512.0f) displacement.z = -512.0f;
            vec_scale_to_length(&displacement, &displacement, (&D_00189E20_view)->capsule_radius);
            FastVecAdd(&(&D_00189E20_view)->position, &previous, &displacement);
        }
        return -1;
    }
    return 1;
}

