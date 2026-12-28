#ifndef B4S_ANDROID10_COMPAT_H
#define B4S_ANDROID10_COMPAT_H

#include <sys/types.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/uio.h>
#include <sched.h>
#include <string.h>
#include <stdint.h>
#include <sys/mman.h>

#ifndef MFD_CLOEXEC
#define MFD_CLOEXEC 0x0001U
#endif
#ifndef MFD_ALLOW_SEALING
#define MFD_ALLOW_SEALING 0x0002U
#endif

#if defined(__ANDROID__) && __ANDROID_API__ < 30

/* ---- cpu_set_t (Bionic API 29 gak punya) ---- */
#ifndef CPU_SETSIZE
#define CPU_SETSIZE 1024
#endif

#ifndef __B4S_CPU_SET_T_DEFINED
#define __B4S_CPU_SET_T_DEFINED
typedef struct {
    unsigned long __bits[CPU_SETSIZE / (8 * sizeof(unsigned long))];
} cpu_set_t;
#endif

#ifndef CPU_ZERO
#define CPU_ZERO(s) memset((s), 0, sizeof(*(s)))
#endif
#ifndef CPU_SET
#define CPU_SET(c, s) ((s)->__bits[(c)/(8*sizeof(unsigned long))] |= \
    (1UL << ((c)%(8*sizeof(unsigned long)))))
#endif
#ifndef CPU_ISSET
#define CPU_ISSET(c, s) (((s)->__bits[(c)/(8*sizeof(unsigned long))] >> \
    ((c)%(8*sizeof(unsigned long)))) & 1UL)
#endif

/* ---- syscall wrappers dengan nama BEDA (hindari bentrok dengan deklarasi Bionic) ---- */
static inline int b4s_sched_setaffinity(pid_t pid, size_t sz, const cpu_set_t *m) {
    return (int)syscall(__NR_sched_setaffinity, pid, sz, m);
}
static inline int b4s_sched_getaffinity(pid_t pid, size_t sz, cpu_set_t *m) {
    return (int)syscall(__NR_sched_getaffinity, pid, sz, m);
}
static inline int b4s_sched_getcpu(void) {
    return (int)syscall(__NR_getcpu, NULL, NULL, NULL);
}
static inline ssize_t b4s_process_vm_readv(pid_t pid,
                                           const struct iovec *local, unsigned long liovcnt,
                                           const struct iovec *remote, unsigned long riovcnt,
                                           unsigned long flags) {
    return (ssize_t)syscall(__NR_process_vm_readv, pid, local, liovcnt,
                            remote, riovcnt, flags);
}
static inline int b4s_memfd_create(const char *name, unsigned int flags) {
    return (int)syscall(__NR_memfd_create, name, flags);
}

/* Alias nama asli -> wrapper (dipakai di call site) */
#define sched_setaffinity   b4s_sched_setaffinity
#define sched_getaffinity   b4s_sched_getaffinity
#define sched_getcpu        b4s_sched_getcpu
#define process_vm_readv    b4s_process_vm_readv
#define memfd_create        b4s_memfd_create

#else

static inline int b4s_memfd_create(const char *name, unsigned int flags) {
    return memfd_create(name, flags);
}

#endif

#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000
#endif

#endif /* B4S_ANDROID10_COMPAT_H */
