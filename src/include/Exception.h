#ifndef EXCEPTION_H_
#define EXCEPTION_H_

#include <string>

/**
 * @brief Error code for invalid user input.
 */
constexpr int INPUT_ERR_CODE = 1;

/**
 * @brief Error code for parsing or reading failures.
 */
constexpr int PARSE_ERR_CODE = 2;

/**
 * @struct Exception
 * @brief Simple exception structure storing an error code and message.
 */
struct Exception {
    /**
     * @brief Numeric error code.
     */
    int code;

    /**
     * @brief Text description of the error.
     */
    std::string text;
};

#endif // EXCEPTION_H_