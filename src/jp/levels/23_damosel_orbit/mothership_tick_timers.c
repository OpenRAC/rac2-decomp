#include "common.h"
#include "units.h"
#include "moby_classes.h"
#include "structs/moby.h"
#include "pvars/mothership.h"
#include "structs/vector.h"
#include "game/math.h"
#include "vector_math.h"
#include "globals/path_end_masks.h"
#include "structs/movie.h"

/* Calls the measured shared helper and reports success. */
/* Does nothing but call a shared helper and report that it worked. */
/* rac1-decomp src/game/movie/videodec.c: videoDecSetStream() */
int mothership_call_helper_return_true_jp(VideoDec *dec, int type, int number, int (*callback)(void *, void *, void *), void *arg) {
    ui_update_help_box_l00_jp(dec, type, number, (int)callback, (int)arg);
    return 1;
}
