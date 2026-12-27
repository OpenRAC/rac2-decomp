#include "common.h"
#include "game/collision.h"
#include "vector_math.h"

#include "moby_classes.h"
#include "pvars/timed_record.h"
#include "structs/moby.h"

/* cam_play_effect_on_target is defined in its dedicated source unit. */

char *directed_shot_create_pal(char *pos, char *dir, float *damage) {
    char axis[16];
    char scaled[16];
    Moby *shot;
    TimedRecordVars *shot_vars;
    gravity_get_up_direction(pos, axis, 1);
    shot = CreateMoby(MOBY_CLASS_TIMED_RECORD_2);
    if (shot) {
        shot_vars = shot->pvars;
        shot_vars->damage = *damage;
        shot_vars->hit_delay = 0x32;
        shot->update_dist = 0xFF;
        shot->draw_dist = 0xFF;
        shot->state = 0;
        qcopy(shot->position, pos);
        qcopy(shot_vars, dir);
        shot_vars->unk_18 = 0;
        shot_vars->unk_14 = 0;
        vec_scale_to_length((float *)scaled, (float *)dir, 1.0f);
        qcopy(shot->rot_rows, scaled);
        FastVecCross(shot->rot_rows[1], shot->rot_rows, (float *)axis);
        vec_scale_to_length(shot->rot_rows[1], shot->rot_rows[1], 1.0f);
        FastVecCross(shot->rot_rows[2], shot->rot_rows[1], shot->rot_rows);
        shot->rot_rows[0][3] = shot->rot_rows[1][3] = shot->rot_rows[2][3] = 0.0f;
    }
    return shot;
}
