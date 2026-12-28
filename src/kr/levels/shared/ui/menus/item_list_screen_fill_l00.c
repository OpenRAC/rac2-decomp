#include "common.h"

/* Store the two scalar floating arguments through the supplied pointer cell; original game role is unknown. */
extern int item_list_fill(char *p);

/* Returns the result of building the id list for the list sub-object embedded in the object. */
int item_list_screen_fill_l00_kr(char *p)
{
    return item_list_fill(p + 712);
}

/* The fixed resident address load_forward_resident_address forwards. */
