#include "common.h"
#include "game/ui.h"


/* Forward owner+8 and the supplied signed word to the measured two-argument setter. */
void popup_set_box_value_l00_pal(unsigned char *owner, int value)
{
    prompt_bar_set_texts_enabled(owner + 8, value);
}
