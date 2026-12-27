#include "dwc/dwc_common.h"
#include "dwc/dwc_init.h"

typedef struct DWCNode {
    u8 mUnk00[0x18];
    /* 0x18 */ struct DWCNode* mNext;
} DWCNode;

static DWCNode* sNodes;

// Frees the list when the library ends.
int fn_806CF030(void) {
    DWCNode* node = sNodes;
    DWCNode* next;

    while (node != NULL) {
        next = node->mNext;
        fn_806A7400(12, node, 0);
        sNodes = next;
        node = next;
    }

    return 0;
}
