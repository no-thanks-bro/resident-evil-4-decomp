#include "emlGuid.h"
#include "cselib.h"

static int initialized = 0;
static u32 next_guid = 0;

int mlGuidInit() {
    if (!initialized) {
        DIntr();
        next_guid = 0;
        EIntr();
        initialized = 1;
    }
    return 0;
}

/* A new number for a sound, never 0 */
u32 CreateGuid() {
    u32 guid;

    DIntr();
    guid = next_guid++;
    if (guid == 0) {
        guid = next_guid++;
    }
    EIntr();
    return guid;
}
