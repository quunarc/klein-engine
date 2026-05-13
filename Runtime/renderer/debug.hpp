#pragma once

namespace Klein
{

#ifdef DEBUG
    bool gl_check_error_(const char* fn, const char *file, int line);

#define GLCALL(x)                                           \
        x;                                                  \
        gl_check_error_(#x, __FILE__, __LINE__);
#else
#define GLCALL(x) x;
#endif

}
