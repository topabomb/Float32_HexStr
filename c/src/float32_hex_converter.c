#include "float32_hex_converter.h"
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdint.h>

/**
 * @brief 使用联合体来安全地访问 float 的二进制位。
 */
typedef union {
    float f;
    uint32_t i;
} Float32Union;

/**
 * @brief 将一个 float32 浮点数转换为一个8字符的十六进制字符串。
 */
int float32_to_hex(float value, char* hex_str, size_t buffer_size) {
    // 输入验证
    if (hex_str == NULL) {
        return FLOAT32_HEX_ERROR_NULL_POINTER;
    }
    
    if (buffer_size < FLOAT32_HEX_BUFFER_SIZE) {
        return FLOAT32_HEX_ERROR_BUFFER_TOO_SMALL;
    }
    
    // 使用联合体来获取浮点数的二进制表示
    Float32Union float_union;
    float_union.f = value;
    
    // 获取32位整数表示
    uint32_t bits = float_union.i;
    
    // 为了确保跨平台输出的一致性，统一转换为大端字节序
    // 提取字节并按大端顺序排列
    uint8_t byte0 = (bits >> 24) & 0xFF;  // 最高有效字节
    uint8_t byte1 = (bits >> 16) & 0xFF;
    uint8_t byte2 = (bits >> 8) & 0xFF;
    uint8_t byte3 = bits & 0xFF;          // 最低有效字节
    
    // 格式化为8字符的大写十六进制字符串（大端序）
    int result = snprintf(hex_str, buffer_size, "%02X%02X%02X%02X", 
                         byte0, byte1, byte2, byte3);
    
    // 检查 snprintf 是否成功，以及是否超出缓冲区
    if (result < 0 || result >= (int)buffer_size) {
        return FLOAT32_HEX_ERROR_BUFFER_TOO_SMALL;
    }
    
    return FLOAT32_HEX_SUCCESS;
}

/**
 * @brief 将一个8字符的十六进制字符串转换为一个 float32 浮点数。
 */
int hex_to_float32(const char* hex_str, float* value) {
    // 输入验证
    if (hex_str == NULL || value == NULL) {
        return FLOAT32_HEX_ERROR_NULL_POINTER;
    }
    
    if (strlen(hex_str) == 0) {
        return FLOAT32_HEX_ERROR_EMPTY_STRING;
    }
    
    // 验证十六进制字符串的格式
    int validation_result = validate_hex_string(hex_str);
    if (validation_result != FLOAT32_HEX_SUCCESS) {
        return validation_result;
    }
    
    // 创建一个工作副本，以便在需要时进行填充
    char padded_hex[FLOAT32_HEX_BUFFER_SIZE];
    size_t input_length = strlen(hex_str);
    
    // 对输入长度进行额外的安全检查
    if (input_length > FLOAT32_HEX_STRING_LENGTH) {
        return FLOAT32_HEX_ERROR_INVALID_HEX;
    }
    
    strncpy(padded_hex, hex_str, sizeof(padded_hex) - 1);
    padded_hex[sizeof(padded_hex) - 1] = '\0';
    
    // 如果需要，填充到8个字符
    pad_hex_string(padded_hex, FLOAT32_HEX_STRING_LENGTH);
    
    // 将十六进制字符串转换为32位整数（按大端序解析）
    uint32_t bits = 0;
    for (int i = 0; i < FLOAT32_HEX_STRING_LENGTH; i++) {
        char c = padded_hex[i];
        uint32_t digit;
        
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'A' && c <= 'F') {
            digit = c - 'A' + 10;
        } else if (c >= 'a' && c <= 'f') {
            digit = c - 'a' + 10;
        } else {
            // 理论上 validate_hex_string 已经检查过，这里是双重保障
            return FLOAT32_HEX_ERROR_INVALID_HEX;
        }
        
        bits = (bits << 4) | digit;
    }
    
    // 使用联合体将二进制位转换为浮点数
    Float32Union float_union;
    float_union.i = bits;
    *value = float_union.f;
    
    return FLOAT32_HEX_SUCCESS;
}

/**
 * @brief 验证一个字符串是否只包含有效的十六进制字符。
 */
int validate_hex_string(const char* hex_str) {
    if (hex_str == NULL) {
        return FLOAT32_HEX_ERROR_NULL_POINTER;
    }
    
    size_t length = strlen(hex_str);
    if (length == 0) {
        return FLOAT32_HEX_ERROR_EMPTY_STRING;
    }
    
    // 检查字符串长度是否合理（允许短于8个字符，因为后续会填充）
    if (length > FLOAT32_HEX_STRING_LENGTH) {
        return FLOAT32_HEX_ERROR_INVALID_HEX;
    }
    
    // 检查每个字符
    for (size_t i = 0; i < length; i++) {
        if (!isxdigit((unsigned char)hex_str[i])) {
            return FLOAT32_HEX_ERROR_INVALID_HEX;
        }
    }
    
    return FLOAT32_HEX_SUCCESS;
}

/**
 * @brief 使用前导零将十六进制字符串填充到指定的目标长度。
 */
void pad_hex_string(char* hex_str, size_t target_length) {
    if (hex_str == NULL) {
        return;
    }
    
    size_t current_length = strlen(hex_str);
    
    // 如果已经达到或超过目标长度，则无需填充
    if (current_length >= target_length) {
        return;
    }
    
    // 安全检查：确保不会超出合理的缓冲区范围
    if (target_length > 32) {  // 一个合理的上限
        return;
    }
    
    size_t padding_needed = target_length - current_length;
    
    // 将现有字符串向右移动
    memmove(hex_str + padding_needed, hex_str, current_length + 1);
    
    // 用前导零填充空出的位置
    for (size_t i = 0; i < padding_needed; i++) {
        hex_str[i] = '0';
    }
}
