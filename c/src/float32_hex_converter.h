#ifndef FLOAT32_HEX_CONVERTER_H
#define FLOAT32_HEX_CONVERTER_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 定义了 float32 与十六进制字符串转换操作的错误码。
 */
typedef enum {
    FLOAT32_HEX_SUCCESS = 0,                // 操作成功
    FLOAT32_HEX_ERROR_NULL_POINTER = -1,    // 输入了空指针
    FLOAT32_HEX_ERROR_BUFFER_TOO_SMALL = -2,// 提供的缓冲区太小
    FLOAT32_HEX_ERROR_INVALID_HEX = -3,     // 包含无效的十六进制字符或格式错误
    FLOAT32_HEX_ERROR_EMPTY_STRING = -4     // 输入了空字符串
} Float32HexResult;

/**
 * @brief 定义了转换过程中使用的常量。
 */
#define FLOAT32_HEX_STRING_LENGTH 8 // 十六进制字符串的标准长度
#define FLOAT32_HEX_BUFFER_SIZE (FLOAT32_HEX_STRING_LENGTH + 1) // 推荐的缓冲区大小（包含末尾的'\0'）

/**
 * @brief 主要的转换函数。
 */

/**
 * @brief 将一个 float32 浮点数转换为一个8字符的十六进制字符串。
 * @param value 要转换的 float32 浮点数值。
 * @param hex_str 用于存储结果的字符缓冲区（大小至少为9字节）。
 * @param buffer_size `hex_str` 缓冲区的总大小。
 * @return 成功时返回 `FLOAT32_HEX_SUCCESS`，失败时返回相应的错误码。
 */
int float32_to_hex(float value, char* hex_str, size_t buffer_size);

/**
 * @brief 将一个8字符的十六进制字符串转换为一个 float32 浮点数。
 * @param hex_str 要转换的、以 null 结尾的十六进制字符串。
 * @param value 用于存储转换结果的 float32 指针。
 * @return 成功时返回 `FLOAT32_HEX_SUCCESS`，失败时返回相应的错误码。
 */
int hex_to_float32(const char* hex_str, float* value);

/**
 * @brief 内部使用的工具函数。
 */

/**
 * @brief 验证一个字符串是否只包含有效的十六进制字符。
 * @param hex_str 要验证的字符串。
 * @return 如果字符串有效，返回 `FLOAT32_HEX_SUCCESS`，否则返回错误码。
 */
int validate_hex_string(const char* hex_str);

/**
 * @brief 使用前导零将十六进制字符串填充到指定的目标长度。
 * @param hex_str 要填充的十六进制字符串（必须有足够的缓冲区空间）。
 * @param target_length 填充后期望的字符串长度。
 */
void pad_hex_string(char* hex_str, size_t target_length);

#ifdef __cplusplus
}
#endif

#endif /* FLOAT32_HEX_CONVERTER_H */
