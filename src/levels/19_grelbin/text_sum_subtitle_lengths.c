#include "common.h"
#include "moby_classes.h"

extern int moby_count_of_class(int);

extern int g_subtitle_total_length __attribute__((sda));

/* Sum of the three subtitles' lengths, kept for the next frame. */
int text_sum_subtitle_lengths(void) {
    int firstLength = moby_count_of_class(MOBY_CLASS_BREAKABLE_PICKUP_SPAWNER);
    int secondLength = moby_count_of_class(MOBY_CLASS_HOMING_COLLECTIBLE);
    int thirdLength = moby_count_of_class(MOBY_CLASS_ARCTIC_LEVIATHAN);
    int total = firstLength + secondLength + thirdLength;

    g_subtitle_total_length = total;
    return total;
}
