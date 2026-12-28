#include "common.h"
#include "structs/ui_kr.h"
#include "structs/weapon_row.h"
#include "game/particles.h"
#include "game/ui.h"
#include "structs/hud.h"
#include "globals/d001fce0.h"
#include "structs/ui/quick_select_screen_construct.h"

/* Forwards one object pointer, eight pointer-plus-constant arguments and a null to ten calls in a fixed order. */
char *quick_select_screen_construct_kr(UiQuickSelectScreen *object)
{
    char *cursor;
    int i;
    UiLabel *text_e;
    UiLabel *text_a;
    UiLabel *text_b;
    UiLabel *text_c;
    UiLabel *text_d;
    UiLabel *text_f;
    UiIcon *widget7D0;
    sprite_construct(&object->back);
    sprite_construct(&object->inner);
    sprite_construct(&object->backdrop);
    sprite_construct(&object->frame);
    sprite_construct(&object->border);
    sprite_construct(&object->panel);
    sprite_construct(&object->name_panel);
    sprite_construct(&object->cursor);
    bar_construct(&object->bar);
    sprite_construct(&object->ring_back);
    sprite_construct(&object->ring_frame);
    cursor = object->ring_slots;
    for (i = 7; i != -1; i--, cursor += 0x4C) sprite_construct(cursor);
    sprite_construct(&object->ring_cursor);
    cursor = object->ring_icons;
    i = 7;
    text_e = &object->first_arrow;
    widget7D0 = &object->icon;
    text_a = &object->title;
    text_f = &object->second_arrow;
    text_b = &object->name_label;
    text_c = &object->left_hint;
    text_d = &object->right_hint;
    for (; i != -1; i--, cursor += 0x3C) icon_construct(cursor);
    icon_construct(widget7D0);
    label_construct(text_a);
    label_construct(text_b);
    label_construct(text_c);
    label_construct(text_d);
    label_construct(text_e);
    label_construct(text_f);
    return object;
}
