#include "common.h"
#include "pvars/beam_endpoint_and_particles.h"
#include "structs/moby.h"

extern float g_spinning_moby_rot_rate __attribute__((sda));

extern void func_002F2270(void *, void *, float);
extern void func_00322F98(void *, void *, float);
extern void func_002F1FF8(void *, void *, float);
extern void func_00324C28(void *, void *, void *);
extern void func_002F1F70(void *, void *, void *);
extern float func_002F3048(float, float);
extern void func_002EA180(void *, void *);
extern void gfx_draw_beam_effect_passes(int);

/* Rebuilds the record's second frame and folds the resident angle step in. */
void moby_update_spinning_frame_orientation(Moby *moby) {
    float buf[4];
    BeamEndpointAndParticlesVars *vars = moby->pvars;
    char *mobyPos = moby->position;
    char *frame = &vars->unk_10;

    func_002F2270(buf, vars->unk_40, 1.0f);
    func_00322F98(buf, buf, vars->angle);
    func_002F1FF8(frame, vars, vars->unk_60);
    func_00324C28(frame, frame, buf);
    vars->unk_20[0] = -vars->unk_10;
    vars->unk_20[1] = -vars->unk_14;
    vars->unk_20[2] = -vars->unk_18;
    func_002F1F70(frame, mobyPos, frame);
    func_002F1F70(vars->unk_20, mobyPos, vars->unk_20);
    vars->angle =
        func_002F3048(vars->angle, g_spinning_moby_rot_rate * 0.000290888245f);
    func_002EA180(gfx_draw_beam_effect_passes, moby);
}
