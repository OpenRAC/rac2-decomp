#include "common.h"
#include "structs/moby_blocks.h"
#include "structs/moby.h"
#include "game/math.h"
#include "game/moby.h"
#include "game/collision.h"
#include "vector_math.h"

/* Per-frame update of an object's controller record (func_L00_0032C638): runs at most once per
   frame counter value, keeps the record's previous result at +0x98, resets the record when a
   frame was skipped, then calls the three update steps with the object's inverse matrix.
   Built with -mno-split-addresses under -G0: the counter is small data, so only the copy reorg
   places in a delay slot is gp-relative. The matrix pointer m is set from the frame-offset-0
   array in a later extended basic block than its first use, so cse cannot turn it back into
   the frame pointer and it lives in a saved register across the calls, as in retail. */
extern void timer_update_ticks_per_frame(void);
extern void moby_start_attachment(char *, char *);
extern void coll_probe_ground_ahead(char *, char *);
extern void moby_l02_steer_toward_target_pal(char *, char *, void *, void *, void *, void *, void *);
extern void coll_move_resolve_collisions(char *, char *, void *, void *, void *);
extern void coll_update_ground_contact(char *, char *, void *, void *, void *);
extern int g_frame_l02_counter __attribute__((sda));

/* Updates one object's controller record once per frame. It resets the record when frames were skipped, then runs the move, collision and ground-check steps. Returns the record's status flags. */
int coll_update_controller_pal(Moby *object, void *target, void *input) {
    float inverse[16], direction[4], rotated[12];
    float previous[4], output0[4], output1[4];
    float *m;
    MoveController *data = (char *)moby_get_vars_word_18(object);
    if (!data)
        return 8;
    if (g_frame_l02_counter == data->last_frame)
        return data->result;
    timer_update_ticks_per_frame();
    matrix_from_basis_rows(inverse, object->rot_rows);
    m = inverse;
    gravity_get_up_direction(object->position, (char *)direction, 0);
    vec_negate_and_forward(object->rot_rows, direction, rotated);
    matrix_mul_vec3(data->velocity, data->velocity, rotated);
    data->last_result = data->result;
    data->result = 0;
    moby_start_attachment(object, data);
    qcopy_nc(previous, object->position);
    if (g_frame_l02_counter - data->last_frame >= 2 || data->last_frame == 0) {
        coll_probe_ground_ahead(object, data);
        data->blocked_frames = 0;
        data->anim_before_turn = 0xFF;
        data->inner_flags &= ~2;
        *(int *)((char *)data + 0xB4) = 0;
        qzero_nc(data->velocity);
    }
    data->last_frame = g_frame_l02_counter;
    moby_l02_steer_toward_target_pal(object, data, target, input, &output0, &output1, m);
    coll_move_resolve_collisions(object, data, &previous, &output1, m);
    coll_update_ground_contact(object, data, target, &previous, m);
    return data->result;
}
