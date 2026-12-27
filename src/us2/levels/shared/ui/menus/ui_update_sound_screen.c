#include "common.h"
#include "structs/ui_us2.h"
#include "game/audio.h"

extern UiState *D_L00_001A904C_2 __attribute__((sda));

/* Same bound-global dispatch as its neighbours, with its own base offset and handler. */
int ui_update_sound_screen_l00_us2(int argument)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        return sound_screen_update(&ui->sound_screen, argument);
    return 0;
}

void ui_draw_sound_screen_l00_us2(void)
{
    UiState *ui = D_L00_001A904C_2;

    if (ui != 0)
        sound_screen_draw(&ui->sound_screen);
}
