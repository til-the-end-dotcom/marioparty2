/* KMC math library: reports an argument that a math function can't take, and sets errno. */
#include "common.h"
#include "libm_except.h"
#include "libfuncs.h"

#define EDOM 33
#define ERANGE 34

extern s32 errno;

// Reports a wrong argument of a math function and returns the value to use.
f64 _mathErrorSet(s32 type, char *name, f64 arg1, f64 arg2, f64 retval) {
    MathException exception;

    exception.type = type;
    exception.name = name;
    exception.arg1 = arg1;
    exception.arg2 = arg2;
    exception.retval = retval;
    if (_mathErrorHook(&exception) == 0) {
        errno = (type == OVERFLOW || type == UNDERFLOW) ? ERANGE : EDOM;
    }
    return exception.retval;
}
