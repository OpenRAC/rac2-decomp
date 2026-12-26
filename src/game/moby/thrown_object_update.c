#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ThrownObject2Vars {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ u8 pad_1C[0x4];
    /* 0x20 */ s32 timer;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
} ThrownObject2Vars;

extern char g_gravity_direction[] __attribute__((section(".sdata")));
extern int g_hud_timer_a MACRO_ADDR;
extern char *g_effect_direction_ptrs[] MACRO_ADDR;
extern char *D_001B27CC_gp SDATA(D_001B27CC);
extern int g_ground_align_override;
extern int g_surface_probe_skip;

extern float g_thrown_object_speed __attribute__((sda)), g_vehicle_probe_lift __attribute__((sda)), g_vehicle_probe_radius __attribute__((sda));
extern int g_hud_timer_a_state __attribute__((sda)), g_thrown_object_timer_init __attribute__((sda));
extern int g_current_game_mode __attribute__((sda));
extern int g_resident_data_base[] MACRO_ADDR;
extern int g_pad_held_flags[];
extern char *g_turret_target_moby[] MACRO_ADDR;
extern char *g_camera_state_ptr[];
extern char g_coll_hit_normal[], g_collision_hit[];
extern float g_random_angle_pairs[][2];
extern void gravity_get_dir_at_object(char *, char *, int);
extern void moby_get_facing_direction(char *, char *);
extern void FastVecScale(char *, char *, float);
extern void FastVecAdd(char *, char *, char *);
extern void vec_scale_to_length(char *, char *, float);
extern int CollLine(char *, char *, int, char *, int);
extern int GetCollHitMaterial(void);
extern int ForceClaimNotice(int, int, int);
extern float math_random_angle(void), math_random_signed_float_range(float, float);
extern void level_store_value_pair(int, void (*)(void));
extern void cam_call_helper(void), moby_set_linked_flag(void);
extern int hud_draw_timer_a(void);
extern void part_steer_effect_direction(char *, char *, int);
extern void vec_transform_or_copy(char *, char *), shop_trigger_current_state_effect(char *, char *);
extern void vec_add_object_direction_scaled(char *, char *, float);
extern void vec_clear_128(char *);
extern unsigned int stub_empty_8(int, int);
extern void cam_switch_to_camera_27(char *, char *, char *);
extern void anim_start_blended(char *, int, int, int);
extern int PlayMobySound(int, int, char *);
extern void pad_clamp_stick_to_vars(char *), moby_steer_heading_to_target(char *), moby_move_with_friction(char *), moby_notify_nearby_of_kind(char *);
extern void snd_play_on_threshold_cross(void);
extern int fast_dec_word_timer(char *), CollideSweptSphere(char *), weapon_get_group(int);
extern float FastVecLength(char *);
extern char *part_spawn_blast_effect_moby(char *, char *, char *, float);
extern void DamageNearbyMobys(char *), table_clear_entry_flag(int), DeleteMoby(char *);
extern void gfx_register_final_draw_callback(void (*)(char *), char *), ring_update_if_below_threshold(char *);
extern void copy_matrix_rotation(char *, char *);
extern void mat_get_euler_angles(char *, char *);
extern int moby_transform_point_and_rotation_by_parent(char *, char *, char *, char *, char *, char *);
extern void euler_rotation_basis(char *, char *), part_queue_ground_shadow(char *, float);

/* Updates a thrown object through its states: flying, hitting something, bouncing, spinning and finally going away. */
void thrown_object_update(Moby *object)
{
    char oldpos[16], ahead[16], behind[16];
    ThrownObject2Vars *data = object->pvars;
    Hero *player;
    int i, result;
    float (*randoms)[2];
    if ((unsigned char)(char)object->state >= 2) {
        gravity_get_dir_at_object(object, g_gravity_direction, 1);
    } else {
        char *p = object->position;
        moby_get_facing_direction(p, g_gravity_direction);
    }
    FastVecScale(g_gravity_direction, g_gravity_direction, -1.0f);
    FastVecScale(ahead, object->rot_rows[2], g_vehicle_probe_lift);
    FastVecAdd(ahead, object->position, ahead);
    FastVecScale(behind, object->rot_rows[2], -1.0f);
    FastVecAdd(behind, object->position, behind);
    if (CollLine(ahead, behind, 2, object, 0)) {
        if (GetCollHitMaterial() == 2) {
            FastVecScale(g_gravity_direction, g_coll_hit_normal, 0.0009765625f);
            vec_scale_to_length(g_gravity_direction, g_gravity_direction, -1.0f);
            *(int *)(g_gravity_direction + 0x14) = 1;
        } else g_ground_align_override = 0;
        if (GetCollHitMaterial() == 6)
            g_surface_probe_skip = 1;
        else g_surface_probe_skip = 0;
    } else {
        g_ground_align_override = 0;
        *(int *)(g_gravity_direction + 0x18) = 0;
    }
    ForceClaimNotice(6, 0, 1);
    /* Each case is its own block: the address-taken locals leave their stack slots when the
     * switch ends, and the attachment block below reuses that space. */
    switch ((unsigned char)(char)object->state) {
    case 0: {
        object->state = 1;
        data->unk_18 = 0;
        object->scale = 0.00025f;
        g_hud_timer_a = 1800;
        object->collision = 0;
        randoms = g_random_angle_pairs;
        i = 97;
        do {
            i--;
            (*randoms)[0] = math_random_angle();
            (*randoms)[1] = math_random_signed_float_range(720.0f, 2160.0f) * 0.0002908882452175021f;
            randoms++;
        } while (i >= 0);
        if (g_resident_data_base[0]) level_store_value_pair(0, hud_draw_timer_a);
    }
        /* fall through */
    case 1: {
        player = &g_hero;
        if (player->state.current == HERO_STATE_APPROACH_TARGET_POSE || g_current_game_mode == 2 || player->state.current == HERO_STATE_STAND_STILL || player->state.current == HERO_STATE_AT_TARGET_POSE || player->state.current == HERO_STATE_BRAKE_AT_TARGET_POSITION ||
            player->state.current == HERO_STATE_LEDGE_HANG_ENTRY || player->state.current == HERO_STATE_LEDGE_HANG || player->state.current == HERO_STATE_BOUNCE_JUMP || player->state.current == HERO_STATE_GRIND) {
            cam_call_helper();
            object->state = 7;
            moby_set_linked_flag();
            data->timer = 0;
            break;
        }
        object->scale += 0.01f;
        if (object->scale > 0.0181099995970726f)
            object->scale = 0.0181099995970726f;
        qcopy(oldpos, object->position);
        FastVecAdd(object->position, object->position, data);
        part_steer_effect_direction(g_effect_direction_ptrs[0], data, 0);
        vec_transform_or_copy(object->position, object->position);
        shop_trigger_current_state_effect(data, data);
        vec_add_object_direction_scaled(object->position, data, 0.003055555745959282f);
        if (CollLine(oldpos, object->position, 2, object, 0)) {
            char *hitinfo = g_collision_hit;
            char *hit = *(char **)(hitinfo + 0x18);
            if (hit && (hit == player->moby || *(short *)(hit + 0xAA) == MOBY_CLASS_SPIDERBOT_GLOVE)) break;
            qcopy(object->position, hitinfo + 0x20);
            vec_clear_128(data);
            ForceClaimNotice(6, 0, 1);
            stub_empty_8(28, 1);
            cam_switch_to_camera_27(object->position, object->rot, object);
            object->state = 2;
            anim_start_blended(object, 1, 0, 10);
            object->anim_speed = 0;
            return;
        }
        break;
    }
    case 2: {
        object->state = 3;
        PlayMobySound(2, 0, object);
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == 2) {
            cam_call_helper();
            object->state = 9;
            data->timer = 0;
        }
        break;
    }
    case 3: {
        pad_clamp_stick_to_vars(object);
        moby_steer_heading_to_target(object);
        moby_move_with_friction(object);
        moby_notify_nearby_of_kind(object);
        snd_play_on_threshold_cross();
        if (fast_dec_word_timer((char *)&g_hud_timer_a)) {
            object->state = 9;
            data->timer = 10;
        }
        if (g_pad_held_flags[0] & 0x20) {
            object->state = 9;
            data->timer = 10;
        }
        if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == 2) {
            cam_call_helper();
            object->state = 9;
            data->timer = 0;
        }
        break;
    }
    case 4: {
        struct {
            char start[16], end[16], velocity[16];
            char *owner;
            int flags, mode;
            float radius, friction, elasticity;
            int field48, field4c, enabled, surface, field58;
        } collision;
        qcopy(oldpos, object->position);
        FastVecAdd(object->position, object->position, data);
        vec_add_object_direction_scaled(object->position, data, 0.006111111491918564f);
        vec_transform_or_copy(object->position, object->position);
        shop_trigger_current_state_effect(data, data);
        qcopy(collision.start, oldpos);
        qcopy(collision.end, object->position);
        qcopy(collision.velocity, data);
        collision.radius = 0.2f;
        collision.friction = 0.85f;
        collision.elasticity = 0.75f;
        collision.enabled = 1;
        collision.owner = object;
        collision.flags = 0;
        collision.mode = 0;
        collision.field48 = 0;
        collision.field4c = 0;
        collision.field58 = 0;
        result = CollideSweptSphere((char *)&collision);
        qcopy(object->position, collision.end);
        qcopy(data, collision.velocity);
        if (result == 2) {
            if (weapon_get_group(collision.surface) || collision.surface == 12) {
                object->state = 9;
                data->timer = 10;
            } else {
                object->state = result;
                vec_clear_128(data);
            }
        } else if (FastVecLength(data) > 0.4f) {
            object->state = 9;
            data->timer = 10;
        }
        break;
    }
    case 9: {
        object->state = 5;
        moby_set_linked_flag();
    }
        /* fall through */
    case 5: {
        char direction[16];
        if (fast_dec_word_timer(&data->timer)) {
            vec_scale_to_length(direction, object->rot_rows, 1.0f);
            part_spawn_blast_effect_moby(object, object->position, direction, object->position[2]);
            PlayMobySound(1, 0, object);
            object->state = 6;
            object->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
            if (g_hero.state.current != HERO_STATE_VISIBOMB || g_current_game_mode == 2) {
                cam_call_helper();
                data->timer = 0;
            } else data->timer = g_thrown_object_timer_init;
            data->unk_24 = 0;
        }
        break;
    }
    case 6: {
        DamageNearbyMobys(object);
        *(float *)&data->unk_24 += g_thrown_object_speed * (1.0f / 60.0f);
        if (fast_dec_word_timer((char *)data + 0x20) && !data->unk_28) object->state = 8;
        break;
    }
    case 7: {
        if (fast_dec_word_timer(&data->timer)) object->state = 8;
        break;
    }
    case 8: {
        if (g_hero.state.current == HERO_STATE_VISIBOMB) stub_empty_8(0, 1);
        if (*(short *)(g_camera_state_ptr[0] + 0x86) == 27) cam_call_helper();
        g_hud_timer_a_state = 0;
        level_store_value_pair(0, 0);
        table_clear_entry_flag((int)D_001B27CC_gp);
        DeleteMoby(object);
        return;
    }
    }
    gfx_register_final_draw_callback(ring_update_if_below_threshold, object);
    if ((unsigned char)(char)object->state >= 2 && g_turret_target_moby[0]) {
        char angles[16], adjusted[16], matrix[64];
        copy_matrix_rotation(matrix, object->rot_rows);
        mat_get_euler_angles(matrix, angles);
        moby_transform_point_and_rotation_by_parent(object, g_turret_target_moby[0], object->position, angles, object->position, adjusted);
        euler_rotation_basis(object->rot_rows, adjusted);
    }
    part_queue_ground_shadow(object, g_vehicle_probe_radius);
}
