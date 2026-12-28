#include "common.h"
#include "structs/menu.h"
#include "structs/memcard.h"
#include "game/gameplay.h"
#include "game/render.h"

/* Sets up a menu text box rectangle that covers the whole menu, with the text centred. */
void pack_image_descriptor_kr(unsigned short *box,MenuScreen *screen) {
 box[0]=0;
 box[1]=screen->height;
 box[2]=0;
 box[3]=screen->width;
 box[4]=screen->width>>1;
 box[5]=screen->height>>1;
 box[8]=0x13;box[9]=0;
}
