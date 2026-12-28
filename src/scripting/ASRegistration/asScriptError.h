/**
 * @file asScriptError.h
 * @brief Errors made by scripts at runtime (missing component, invalid entity, ...)
 *
 * @author SuperChabs
 * @date 27.12.26
 */

#pragma once

#include <string>

/**
 * @brief Logs a script error with the script file and line that caused it.
 * The same error from the same line is logged once per Play session, so OnUpdate does not flood the log.
 */
namespace asScriptError {
    void Report(const std::string &function, const std::string &message);

    /// @brief Forgets reported errors, so the next Play session logs them again
    void ResetReported();
}
