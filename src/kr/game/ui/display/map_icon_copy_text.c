#include "common.h"
#include "structs/map_overlay.h"
#include "structs/text/korean_font.h"
#include "game/text.h"

extern MapOverlay g_map_overlay_state;

/* Copies the name of a map icon to a buffer. A Korean letter has two bytes, and both are copied together. */
void map_icon_copy_text_kr(int index, unsigned char *output)
{
    unsigned char temporary[80]; /* not used here, the USA version formats a number in it */
    unsigned char c;
    const unsigned char *source = GetLocalizedString(g_map_overlay_state.icons[index].text_id);

    if (!source) {
        return;
    }
    while ((c = *source) != 0) {
        int two_bytes = *source >= KOREAN_LETTER_FIRST_BYTE;

        *output++ = *source++;
        if (two_bytes) {
            *output++ = *source++;
        }
    }
    do {
        *output = *source;
    } while (0);
}
