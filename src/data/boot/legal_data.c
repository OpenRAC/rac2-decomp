/* Boot: objects of its legal_data section, by address (tools/data_in_c.py). */
#include "data.h"

u8 section_legal_data_next[] DATA_SECTION(section_legal_data_next) = {
#include "data_inc/section_legal_data_next.inc"
};
