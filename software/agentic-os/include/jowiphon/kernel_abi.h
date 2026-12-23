/**
 * Jowiphon Agentic OS — Kernel ABI (C)
 *
 * Stable C interface between kernel and agent runtime.
 * Classification: PROPOSED stub — not a real kernel implementation.
 */
#ifndef JOWIPHON_KERNEL_ABI_H
#define JOWIPHON_KERNEL_ABI_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Capability / handle type (opaque to userspace agents). */
typedef uint64_t jow_cap_t;

#define JOW_CAP_INVALID ((jow_cap_t)0)

/* Result codes (kernel → runtime). */
typedef enum jow_status {
    JOW_OK = 0,
    JOW_ERR_NOMEM = 1,
    JOW_ERR_INVAL = 2,
    JOW_ERR_PERM  = 3,
    JOW_ERR_AGAIN = 4,
    JOW_ERR_IO    = 5
} jow_status_t;

/* Memory mapping flags. */
enum {
    JOW_MAP_READ  = 1u << 0,
    JOW_MAP_WRITE = 1u << 1,
    JOW_MAP_EXEC  = 1u << 2,
    JOW_MAP_FIXED = 1u << 3
};

/* Minimal syscall surface (stubs). */
jow_status_t jow_sys_yield(void);
jow_status_t jow_sys_exit(int code);

jow_status_t jow_sys_map(void *hint, size_t len, unsigned flags,
                         jow_cap_t *out_cap, void **out_addr);
jow_status_t jow_sys_unmap(jow_cap_t mem_cap);

jow_status_t jow_sys_channel_create(jow_cap_t *out_a, jow_cap_t *out_b);
jow_status_t jow_sys_channel_send(jow_cap_t chan, const void *buf, size_t len);
jow_status_t jow_sys_channel_recv(jow_cap_t chan, void *buf, size_t maxlen, size_t *out_len);

jow_status_t jow_sys_cap_duplicate(jow_cap_t src, jow_cap_t *out);
jow_status_t jow_sys_cap_revoke(jow_cap_t cap);

#ifdef __cplusplus
}
#endif

#endif /* JOWIPHON_KERNEL_ABI_H */
