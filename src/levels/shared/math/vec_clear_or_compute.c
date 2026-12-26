#include "common.h"
#include "game/gameplay.h"
#include "game/collision.h"

typedef void *V;

extern int g_hero_height_zone_active;


/* Clears the vector, or computes it from the object when the global switch is set. */
void vec_clear_or_compute(V object,V vector) {
 if(g_hero_height_zone_active==0) {
  set_vector_unit_z(vector);
  return;
 }
 gravity_get_up_direction(object,vector,1);
}
