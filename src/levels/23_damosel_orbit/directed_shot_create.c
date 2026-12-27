#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "pvars/ribbon_trail.h"
#include "pvars/timed_record.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/collision.h"
#include "game/math.h"

/* cam_play_effect_on_target is defined in its dedicated source unit. */

/* Creates a shot object that flies in a direction and carries a damage amount. */
char *directed_shot_create(char *pos, char *dir, float *damage) {
    char axis[16];
    char scaled[16];
    Moby *obj;
    TimedRecordVars *state;
    gravity_get_up_direction(pos, axis, 1);
    obj = CreateMoby(MOBY_CLASS_TIMED_RECORD_2);
    if (obj) {
        state = obj->pvars;
        state->damage = *damage;
        state->hit_delay = 0x3C;
        obj->update_dist = 0xFF;
        obj->draw_dist = 0xFF;
        obj->state = 0;
        qcopy(obj->position, pos);
        qcopy(state, dir);
        state->unk_18 = 0;
        state->unk_14 = 0;
        vec_scale_to_length((float *)scaled, (float *)dir, 1.0f);
        qcopy(obj->rot_rows, scaled);
        FastVecCross(obj->rot_rows[1], obj->rot_rows, (float *)axis);
        vec_scale_to_length(obj->rot_rows[1], obj->rot_rows[1], 1.0f);
        FastVecCross(obj->rot_rows[2], obj->rot_rows[1], obj->rot_rows);
        obj->rot_rows[0][3] = obj->rot_rows[1][3] = obj->rot_rows[2][3] = 0.0f;
    }
    return obj;
}


extern float g_camera_eye_l23[];

/* builds two vectors from the sources, rotates one by the measured angle and writes the result */
/* Works out a curve control point by turning a sideways direction by a random angle. */
void math_compute_curve_control_point(Moby *obj, float *dst, VecQuad *src1, VecQuad *src2, float scale) {
    VecQuad loc[6];
    VecQuad va;
    VecQuad vb;
    RibbonTrailVars *vars;
    s16 randRange;
    s32 angle_deg;
    float angle;
    float offset;

    va = *src2;
    vb = *src1;
    loc[1] = va;
    loc[0] = vb;
    vars = obj->pvars;
    FastVecSub((float *)&loc[2], (float *)loc, (float *)&loc[1]);
    FastVecSub((float *)&loc[3], (float *)loc, g_camera_eye_l23);
    FastVecCross((float *)&loc[4], (float *)&loc[3], (float *)&loc[2]);
    vec_scale_to_length((float *)&loc[4], (float *)&loc[4], 1.0f);
    randRange = vars->life;
    angle_deg = math_random_int_range(-randRange, randRange);
    angle_deg = (((s32)obj->state_time << vars->angle_shift) + angle_deg) % 360 - 180;
    angle = FastNormalizeAngle((float)angle_deg * DEG(1));
    offset = FastSin(angle) * scale;
    FastVecScale((float *)&loc[5], (float *)&loc[4], offset);
    FastVecAdd(dst, (float *)loc, (float *)&loc[5]);
}


/* Per-frame update of the boss part object: runs its main update, then counts a frame. */
/* rac1-decomp src/core/kernel/exit.c: Exit() */
void boss_part_update(int status) {
    boss_part_init_health();
    boss_part_count_frame(status);
}

/* increments the 16-bit counter at object + 0x96 while it stays below 0xFFFF */
/* Counts one more frame for the object, stopping at the largest value. */
void boss_part_count_frame(u8 *moby) {
    u16 *counter = (u16 *)(moby + 0x96);
    u16 value = *counter;

    if (value <= 0xFFFE) {
        *counter = value + 1;
    }
}

/* gfx_draw_fading_glowing_beam is defined in its dedicated source unit. */

/* increments the 16-bit counter at object + 0x96 while it stays below 0xFFFF */
/* Counts one more frame for the object, stopping at the largest value. */
void effect_controller_count_frame(Moby *moby) {
    u16 *counter = (u16 *)(&moby->state_time);
    u16 value = *counter;

    if (value <= 0xFFFE) {
        *counter = value + 1;
    }
}

/* increments the 16-bit counter at object + 0x96 while it stays below 0xFFFF */
/* Counts one more frame for the object, stopping at the largest value. */
void counter_effect_count_frame(u8 *moby) {
    u16 *counter = (u16 *)(moby + 0x96);
    u16 value = *counter;

    if (value <= 0xFFFE) {
        *counter = value + 1;
    }
}

extern void cam_swingshot_update(void);

extern void cam_aim_at_hero(s32);

/* prepares the shared object then hands it to the shared starter */
/* Prepares the shared object and then starts it with the given value. */
/* rac1-decomp src/core/kernel/exit.c: Exit() */
void shared_object_start_with_value(int status) {
    cam_swingshot_update();
    cam_aim_at_hero(status);
}
