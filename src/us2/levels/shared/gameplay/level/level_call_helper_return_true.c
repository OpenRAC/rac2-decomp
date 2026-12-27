#include "common.h"

extern void module_call_handler_any(void);

/* Calls a level helper and always says it worked (USA v2.00 copy). */
int level_call_helper_return_true_us2(void) {
    module_call_handler_any();
    return 1;
}
