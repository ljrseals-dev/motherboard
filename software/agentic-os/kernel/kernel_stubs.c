/**
 * Jowiphon kernel ABI stubs — host development only.
 * Classification: PROPOSED. Not a real kernel.
 */
#include "jowiphon/kernel_abi.h"
#include <stdlib.h>
#include <string.h>

/* Trivial in-process simulation for unit tests. */
static uint64_t next_cap = 1;

jow_status_t jow_sys_yield(void) { return JOW_OK; }

jow_status_t jow_sys_exit(int code) {
    (void)code;
    return JOW_OK;
}

jow_status_t jow_sys_map(void *hint, size_t len, unsigned flags,
                         jow_cap_t *out_cap, void **out_addr) {
    (void)hint;
    (void)flags;
    if (!out_cap || !out_addr || len == 0) return JOW_ERR_INVAL;
    void *p = aligned_alloc(64, len);
    if (!p) return JOW_ERR_NOMEM;
    memset(p, 0, len);
    *out_addr = p;
    *out_cap = next_cap++;
    return JOW_OK;
}

jow_status_t jow_sys_unmap(jow_cap_t mem_cap) {
    (void)mem_cap;
    /* Real kernel would free by capability; stub leaks intentionally for simplicity. */
    return JOW_OK;
}

jow_status_t jow_sys_channel_create(jow_cap_t *out_a, jow_cap_t *out_b) {
    if (!out_a || !out_b) return JOW_ERR_INVAL;
    *out_a = next_cap++;
    *out_b = next_cap++;
    return JOW_OK;
}

jow_status_t jow_sys_channel_send(jow_cap_t chan, const void *buf, size_t len) {
    (void)chan;
    (void)buf;
    (void)len;
    return JOW_OK; /* drop on floor in stub */
}

jow_status_t jow_sys_channel_recv(jow_cap_t chan, void *buf, size_t maxlen, size_t *out_len) {
    (void)chan;
    (void)buf;
    (void)maxlen;
    if (out_len) *out_len = 0;
    return JOW_ERR_AGAIN;
}

jow_status_t jow_sys_cap_duplicate(jow_cap_t src, jow_cap_t *out) {
    if (!out || src == JOW_CAP_INVALID) return JOW_ERR_INVAL;
    *out = next_cap++;
    return JOW_OK;
}

jow_status_t jow_sys_cap_revoke(jow_cap_t cap) {
    (void)cap;
    return JOW_OK;
}
