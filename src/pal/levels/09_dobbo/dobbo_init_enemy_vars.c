#include "common.h"
#include "structs/path.h"
#include "pal_units.h"
#include "pal_frames.h"
#include "game/gameplay.h"
#include "game/audio.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/moby.h"


#include "pvars/patrol_drone.h"
#include "structs/moby.h"

extern float math_random_signed_float_range(float, float);
extern int FloatToInt(float);
extern void anim_start_blended_pal(void *, int, int, int);
extern float g_dobbo_height_base_offset __attribute__((sda));
extern LevelPath *g_paths_l09[];
typedef struct {
    char pad_0[0x28];
    signed char field_28;
    char pad_29[0x7];
    int field_30;
    char pad_34[0x14];
    signed char field_48;
    char pad_49[0x1];
    signed char field_4A;
    char pad_4B[0x15];
    signed char field_60;
    signed char field_61;
    signed char field_62;
    char pad_63[0x3];
    signed char field_66;
    signed char field_67;
    char pad_68[0x4];
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    char pad_88[0x4];
    float field_8C;
    char pad_90[0x8];
    int field_98;
    char pad_9C[0x20];
    signed char field_BC;
    signed char field_BD;
    signed char field_BE;
    signed char field_BF;
    char pad_C0[0x2];
    signed char field_C2;
    signed char field_C3;
    char pad_C4[0x2];
    signed char field_C6;
    char pad_C7[0x39];
    float field_100;
    float field_104;
    float field_108;
    float field_10C;
    float field_110;
    char pad_114[0x18];
    float field_12C;
    float field_130;
    char pad_134[0x4];
    int field_138;
    int field_13C;
    char pad_140[0x9C];
    float field_1DC;
    char pad_1E0[0x2];
    short field_1E2;
    short field_1E4;
    char pad_1E6[0x1A];
    float field_200;
    char pad_204[0x8];
    float field_20C;
    float field_210;
    char pad_214[0x2C];
    int field_240;
    char pad_244[0xC];
    int field_250;
    int field_254;
    int field_258;
    char pad_25C[0x4];
    float field_260;
    float field_264;
    char pad_268[0xC];
    short field_274;
    char pad_276[0x12];
    float field_288;
    int field_28C;
    char pad_290[0x4];
    float field_294;
} DobboInitData;

/* Runs on the object's first update: fills in its record's defaults, resolves the angles from
   degrees and, when the record names a path node, moves the object to it. */
void dobbo_init_enemy_vars_pal(Moby *obj) {
    DobboInitData *data = obj->pvars;
    float value;
    int one;
    data->field_288 = coll_probe_ground_height_below(obj->position, 0, 0.5f);
    value = data->field_288 + g_dobbo_height_base_offset;
    data->field_294 = value;
    if (value < data->field_264) data->field_294 = data->field_264;
    data->field_274 = -1;
    if (data->field_260 == -1.0f) data->field_260 = DEG(1) * math_random_signed_float_range(25.0f, 100.0f);
    else data->field_260 *= DEG(1);
    data->field_48 = FloatToInt(15.0f);
    data->field_4A = FloatToInt(2.4f);
    data->field_60 = 9;
    data->field_61 = 0;
    data->field_62 = 0;
    data->field_66 = 0;
    data->field_67 = 0;
    one = 1;
    data->field_6C = 0.120000005f;
    data->field_70 = PAL_SPEED(PER_SEC(4));
    data->field_98 = one;
    data->field_78 = 0.012f;
    data->field_7C = data->field_74 = 0.006f;
    data->field_80 = 0.5f;
    data->field_84 = g_dobbo_height_base_offset;
    data->field_8C = 0.4f;
    data->field_C3 = data->field_C2 = data->field_BF = data->field_BE = data->field_BD = data->field_BC = -1;
    data->field_C6 = one;
    data->field_100 = 1.0f;
    data->field_104 = 1.1f;
    data->field_10C = data->field_108 = 2.8f;
    data->field_110 = PI;
    data->field_130 = DEG(1440);
    data->field_12C = 0.00112f;
    if (data->field_258 != -1) data->field_13C = data->field_258;
    else data->field_13C = data->field_254;
    data->field_1E4 = 200;
    data->field_138 |= 0x10;
    data->field_1DC = data->field_260 * DEG(1);
    data->field_1E2 = 100;
    moby_set_controller_speed_limits(obj, PAL_ACCEL(0.006666667f), PAL_SPEED(PER_SEC(4)), PAL_SPEED(PER_SEC(DEG(2880))), PAL_SPEED(PER_SEC(DEG(2880))));
    qcopy((char *)data+0x1F0, obj->position);
    data->field_200 = 1.0f;
    data->field_20C = 5.0f;
    data->field_210 = 10.0f;
    data->field_28 = 3;
    data->field_28C = data->field_240;
    data->field_30 = 0;
    if (data->field_250 != -1) {
        qcopy(obj->position, (char *)g_paths_l09[data->field_250]->points);
        moby_set_state(obj, 1, 0);
    } else moby_set_state(obj, 2, 2);
    if (obj->next_seq) anim_start_blended_pal(obj, 0, 0, 1);
}

/*
 * dobbo_fire_shots_at_hero_pal, the PAL copy of dobbo_fire_shots_at_hero: the same C, where 600 becomes 500,
 * 0.016666668f becomes 0.020000001f, and g_dobbo_shot_cooldown and g_dobbo_shot_delay are read as words and
 * scaled to 50 Hz.
 */
extern void vec_scale_to_length(float, void *, void *);
extern float g_dobbo_shot_speed __attribute__((sda));
extern float g_dobbo_projectile_size __attribute__((sda));
extern s32 g_dobbo_shot_interval __attribute__((sda));
extern s32 g_dobbo_shot_sound __attribute__((sda));
extern s32 g_dobbo_shot_cooldown __attribute__((sda));
extern s32 g_dobbo_burst_count __attribute__((sda));
extern s32 g_dobbo_shot_delay __attribute__((sda));
extern float vec_distance_xy(char *moby, char *a1);
extern void FastVecSub(float *moby, char *a1, float *a2);

/* Shoots at the hero when he is close: picks a muzzle, fires a shot, plays a sound and then waits to reload (PAL: 50 Hz timings). */
void dobbo_fire_shots_at_hero_pal(Moby *moby) {
    PatrolDroneVars *vars = moby->pvars;
    float matrix[16];
    float aim_vec[4];

    {
        if (vars->has_noticed != 0 && vec_distance_xy(vars->point, vars->aim.moby->position) < 3.0f) {
            vars->life = 500;
            if (vars->attack_delay == 0 && vars->shot_delay == 0) {
                moby_transform_joint_point(moby, vars->gun_side + 4, matrix);
                if (vars->is_diving && vec_distance_xy(vars->aim.position, vars->point) < 3.0f) {
                    FastVecSub(aim_vec, vars->aim.position, matrix + 12);
                } else {
                    FastVecSub(aim_vec, vars->point, matrix + 12);
                }
                vec_scale_to_length(g_dobbo_shot_speed * PAL_SPEED(PER_SEC(1)), aim_vec, aim_vec);
                projectile_l09_spawn(matrix + 12, moby, aim_vec, 1, 1, (float)vars->info.damage, g_dobbo_projectile_size, 1.0f, 0.5f);
                if (vars->timer_42A % g_dobbo_shot_interval == 0)
                    PlayMobySound(g_dobbo_shot_sound, 0, moby);
                vars->gun_side ^= 1;
                vars->timer_42A += 1;
                vars->shot_delay = PAL_FRAMES(g_dobbo_shot_cooldown);
                if (g_dobbo_burst_count < vars->timer_42A) {
                    vars->timer_42A = 0;
                    vars->attack_delay = PAL_FRAMES(g_dobbo_shot_delay);
                }
            }
        } else if (vars->shot_delay == 0) {
            if (fast_dec_byte_timer(&vars->timer_42A) == 0)
                vars->shot_delay = PAL_FRAMES(g_dobbo_shot_cooldown);
        }
    }
}
