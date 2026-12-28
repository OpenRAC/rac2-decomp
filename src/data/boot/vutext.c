/* The boot executable: objects of its vutext section, by address (tools/data_in_c.py). */
#include "data.h"

char g_moby_vu0_program[2656] DATA_SECTION(D_00100080) = {
#include "data_inc/D_00100080.inc"
};

/* It also covers seven VU1 programs behind it: PartProc, the shrubs, TfragProc and TieProc (docs/game/vu-microprograms.md). */
char g_frame_vu0_program[57088] DATA_SECTION(D_00100AE0) = {
#include "data_inc/D_00100AE0.inc"
};

char g_vu0_patch_program[832] DATA_SECTION(D_0010E9E0) = {
#include "data_inc/D_0010E9E0.inc"
};

u16 g_font_vu_program_size DATA_SECTION(D_0010ED20) = {
#include "data_inc/D_0010ED20.inc"
};

s16 D_0010ED20_next DATA_SECTION(D_0010ED20_next) = {
#include "data_inc/D_0010ED20_next.inc"
};

char g_font_vu_program[4736] DATA_SECTION(D_0010ED30) = {
#include "data_inc/D_0010ED30.inc"
};

u16 g_moby_vu_program_size DATA_SECTION(D_0010FFB0) = {
#include "data_inc/D_0010FFB0.inc"
};

s16 D_0010FFB0_next DATA_SECTION(D_0010FFB0_next) = {
#include "data_inc/D_0010FFB0_next.inc"
};

/* From 0x1129B0 on this is program 56883, which nothing loads. */
char g_moby_vu_program[21024] DATA_SECTION(D_0010FFC0) = {
#include "data_inc/D_0010FFC0.inc"
};
