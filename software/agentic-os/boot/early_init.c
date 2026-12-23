/**
 * Early userspace / runtime bootstrap sketch (C).
 * Classification: PROPOSED.
 */
#include "jowiphon/kernel_abi.h"
#include <stdio.h>

int jow_early_init(void) {
    /* In a real system: map runtime image, set up initial caps, hand off to C++ runtime. */
    jow_status_t st = jow_sys_yield();
    if (st != JOW_OK) {
        return (int)st;
    }
    return 0;
}

#ifdef JOW_BOOT_STANDALONE
int main(void) {
    int rc = jow_early_init();
    printf("jow_early_init -> %d\n", rc);
    return rc;
}
#endif
