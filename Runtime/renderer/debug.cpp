#include "debug.hpp"
#include "platform/logger.hpp"
#include <glad.h>

namespace Klein
{

#ifdef DEBUG

bool gl_check_error_(const char* fn, const char *file, int line)
{
    GLenum error_code(glGetError());
    bool error_occured = true;
    while (error_code != GL_NO_ERROR)
    {
        std::string error;
        switch (error_code)
        {
            case GL_INVALID_ENUM:                  error = "INVALID_ENUM"; break;
            case GL_INVALID_VALUE:                 error = "INVALID_VALUE"; break;
            case GL_INVALID_OPERATION:             error = "INVALID_OPERATION"; break;
            case GL_STACK_OVERFLOW:                error = "STACK_OVERFLOW"; break;
            case GL_STACK_UNDERFLOW:               error = "STACK_UNDERFLOW"; break;
            case GL_OUT_OF_MEMORY:                 error = "OUT_OF_MEMORY"; break;
            case GL_INVALID_FRAMEBUFFER_OPERATION: error = "INVALID_FRAMEBUFFER_OPERATION"; break;
            default:;
        }
        error_occured = false;
        error_code = glGetError();
        K_ERROR("{} : {} at {}:{}", error, fn, file, line);
    }
    return error_occured;
}

#endif

}
