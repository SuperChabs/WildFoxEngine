#pragma once

#include "core/logging/Logger.h"

#ifndef AS_CHECK
#define AS_CHECK(r, msg)                                                         \
    do {                                                                         \
        if ((r) < 0) {                                                           \
            Logger::Log(LogLevel::ERROR, std::string("AS Register failed: ")     \
                        + (msg) + " code: " + std::to_string(r));                \
            return;                                                              \
        }                                                                        \
    } while (0)
#endif

#ifndef AS_CHECK_MATH
#define AS_CHECK_MATH(r, msg)                                                    \
    do {                                                                         \
        if ((r) < 0) {                                                           \
            Logger::Log(LogLevel::ERROR, std::string("AS Register failed: ")     \
                        + (msg) + " code: " + std::to_string(r));                \
            return false;                                                        \
        }                                                                        \
    } while (0)
#endif

#ifndef AS_REG
#define AS_REG(e, decl, fn)                                                                 \
    do {                                                                                    \
        int _r = (e)->RegisterGlobalFunction(decl.c_str(), asFUNCTION(fn), asCALL_CDECL);   \
        AS_CHECK_MATH(_r, decl);                                                            \
    } while (0)
#endif