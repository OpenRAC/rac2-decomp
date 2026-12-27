#include "common.h"
#include "structs/vector.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/collision.h"
#include "game/moby.h"
/* SweepAndDrawRibbonRing: own -G8 unit (default game profile by name). */

/* Constructs and clips the expanding ring, then draws its two surfaces. */
