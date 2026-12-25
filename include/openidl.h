/* One side of an interface, as the other sees it within a process (SPEC.md, clause 6). */
#ifndef OPENIDL_H
#define OPENIDL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The convention of openkal's images (openkal, clause 12.2): System V's on x86-64, whatever the system's. */
#if defined(__x86_64__) && defined(_WIN32)
#define OPENIDL_CALL __attribute__((sysv_abi))
#elif defined(_M_X64) && !defined(__x86_64__)
#error "openidl.h: MSVC cannot declare System V's convention, which a side's function has on x86-64. Compile what includes this header with clang or GCC."
#define OPENIDL_CALL
#else
#define OPENIDL_CALL
#endif

enum {
    openidl_result  = 0,    /* the answer is the function's result */
    openidl_failure = 1,    /* the answer is the exception it threw: its type's name and its message */
    openidl_ended   = 2     /* this side is no more: the answer is a sentence */
};

/* Calls function `function' of the object `object' of the side `self'. The arguments are `size' bytes; the answer lies
 * with the side that was called until the same thread calls it again. No exception leaves it.
 *
 *   object 0      the side: function 1 makes an object of its interface and answers its number, 0 ends the side
 *   function 0    of any object: it will not be used again */
typedef int OPENIDL_CALL openidl_call(void* self, uint32_t object, uint32_t function,
                                      const void* arguments, uint64_t size,
                                      const void** answer, uint64_t* answer_size);

struct openidl_side {
    void*         self;
    openidl_call* call;
};

#ifdef __cplusplus
}
#endif
#endif /* OPENIDL_H */
