#include "test_framework.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// 全局测试统计变量
TestStats g_test_stats = {0, 0, 0, 1};

/**
 * @brief 检查两个浮点数是否近似相等，能正确处理NaN和无穷大。
 */
int float_equals(float a, float b, float tolerance) {
    // 处理特殊情况
    if (isnan(a) && isnan(b)) {
        return 1;  // 两个都是NaN
    }
    if (isinf(a) && isinf(b)) {
        return (signbit(a) == signbit(b));  // 符号相同的无穷大
    }
    if (isnan(a) || isnan(b) || isinf(a) || isinf(b)) {
        return 0;  // 其中一个是特殊值，另一个不是
    }
    
    // 处理零值
    if (a == 0.0f && b == 0.0f) {
        return 1;  // 两个都是零（包括正零和负零）
    }
    
    // 常规比较
    return fabsf(a - b) <= tolerance;
}

/**
 * @brief 检查一个浮点数是否为NaN。
 */
int is_nan_float(float value) {
    return isnan(value);
}

/**
 * @brief 从CSV文件加载测试向量。
 */
int load_test_vectors(const char* filename, TestVector* vectors, int max_vectors) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("警告: 无法打开测试向量文件: %s\n", filename);
        return 0;
    }

    char line[256];
    int count = 0;
    while (fgets(line, sizeof(line), file) && count < max_vectors) {
        // 跳过注释行和空行
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }

        // 解析CSV行
        char* float_str = strtok(line, ",\n\r");
        char* hex_str = strtok(NULL, ",\n\r");

        if (float_str && hex_str) {
            strncpy(vectors[count].float_str, float_str, sizeof(vectors[count].float_str) - 1);
            vectors[count].float_str[sizeof(vectors[count].float_str) - 1] = '\0';
            
            strncpy(vectors[count].hex_string, hex_str, sizeof(vectors[count].hex_string) - 1);
            vectors[count].hex_string[sizeof(vectors[count].hex_string) - 1] = '\0';
            
            count++;
        }
    }

    fclose(file);
    return count;
}
