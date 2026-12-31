#ifndef B4S_ANDROID10_COMPAT_H
#define B4S_ANDROID10_COMPAT_H

/* Android 10 (API 29): bionic has no memfd_create wrapper, so call the syscall. */
#include <sys/syscall.h>
#include <unistd.h>

#ifndef MFD_CLOEXEC
#define MFD_CLOEXEC 0x0001U
#endif

static inline int b4s_memfd_create(const char *name, unsigned int flags) {
    return (int)syscall(__NR_memfd_create, name, flags);
}

#endif
