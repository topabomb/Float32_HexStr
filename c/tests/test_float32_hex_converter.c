#include "test_framework.h"
#include "../src/float32_hex_converter.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h> // For strtof

#define MAX_TEST_VECTORS 100
#define FLOAT_TOLERANCE 1e-7f

/**
 * @brief 使用从CSV文件加载的测试向量进行全面的双向转换测试。
 */
void test_with_vectors() {
    TEST_START("基于CSV文件的双向转换测试");

    TestVector vectors[MAX_TEST_VECTORS];
    int num_vectors = load_test_vectors("tests/test_vectors.csv", vectors, MAX_TEST_VECTORS);
    
    ASSERT_TRUE(num_vectors > 0);
    printf("  加载了 %d 个测试向量。\n", num_vectors);

    for (int i = 0; i < num_vectors; i++) {
        char generated_hex[FLOAT32_HEX_BUFFER_SIZE];
        float generated_float;
        
        // 将CSV中的浮点数字符串转换为float
        float original_float = strtof(vectors[i].float_str, NULL);

        // --- 验证方向 1: Float -> Hex -> Float ---
        int res1 = float32_to_hex(original_float, generated_hex, sizeof(generated_hex));
        ASSERT_EQ_INT(FLOAT32_HEX_SUCCESS, res1);

        int res2 = hex_to_float32(generated_hex, &generated_float);
        ASSERT_EQ_INT(FLOAT32_HEX_SUCCESS, res2);

        // 使用容差和特殊值检查来比较浮点数
        if (!float_equals(original_float, generated_float, FLOAT_TOLERANCE)) {
            printf(COLOR_RED "  [Float->Hex->Float] 验证失败: %s\n", vectors[i].float_str);
            printf(COLOR_RED "    原始值: %s, 转换后: %f\n", vectors[i].float_str, generated_float);
            g_test_stats.current_test_passed = 0;
        }

        // --- 验证方向 2: Hex -> Float -> Hex ---
        int res3 = hex_to_float32(vectors[i].hex_string, &generated_float);
        ASSERT_EQ_INT(FLOAT32_HEX_SUCCESS, res3);

        int res4 = float32_to_hex(generated_float, generated_hex, sizeof(generated_hex));
        ASSERT_EQ_INT(FLOAT32_HEX_SUCCESS, res4);

        // 十六进制字符串应该精确匹配
        if (strcmp(vectors[i].hex_string, generated_hex) != 0) {
            // 对于NaN，多种表示都是合法的，这里做一个特殊处理
            // 如果原始值是NaN，并且转换后的值也是NaN，我们认为它是通过的
            if (is_nan_float(original_float) && is_nan_float(generated_float)) {
                // 这是可接受的NaN表示差异
            } else {
                printf(COLOR_RED "  [Hex->Float->Hex] 验证失败: %s\n", vectors[i].hex_string);
                printf(COLOR_RED "    原始值: %s, 转换后: %s\n", vectors[i].hex_string, generated_hex);
                g_test_stats.current_test_passed = 0;
            }
        }
    }

    TEST_END();
}

/**
 * @brief 测试硬编码的边界值。
 */
void test_boundary_cases() {
    TEST_START("硬编码的边界值测试");

    char hex_buffer[FLOAT32_HEX_BUFFER_SIZE];
    float float_result;

    // --- Test Case: 0.0f ---
    float32_to_hex(0.0f, hex_buffer, sizeof(hex_buffer));
    ASSERT_EQ_STR("00000000", hex_buffer);
    hex_to_float32("00000000", &float_result);
    ASSERT_TRUE(float_equals(0.0f, float_result, 0.0f));

    // --- Test Case: -0.0f ---
    float32_to_hex(-0.0f, hex_buffer, sizeof(hex_buffer));
    ASSERT_EQ_STR("80000000", hex_buffer);
    hex_to_float32("80000000", &float_result);
    ASSERT_TRUE(float_equals(-0.0f, float_result, 0.0f));
    ASSERT_TRUE(signbit(float_result));

    // --- Test Case: Positive Infinity ---
    float32_to_hex(INFINITY, hex_buffer, sizeof(hex_buffer));
    ASSERT_EQ_STR("7F800000", hex_buffer);
    hex_to_float32("7F800000", &float_result);
    ASSERT_TRUE(isinf(float_result) && float_result > 0);

    // --- Test Case: Negative Infinity ---
    float32_to_hex(-INFINITY, hex_buffer, sizeof(hex_buffer));
    ASSERT_EQ_STR("FF800000", hex_buffer);
    hex_to_float32("FF800000", &float_result);
    ASSERT_TRUE(isinf(float_result) && float_result < 0);

    // --- Test Case: NaN (Quiet) ---
    hex_to_float32("7FC00000", &float_result);
    ASSERT_TRUE(isnan(float_result));

    // --- Test Case: Max Float (FLT_MAX) ---
    float32_to_hex(3.402823466e+38f, hex_buffer, sizeof(hex_buffer));
    ASSERT_EQ_STR("7F7FFFFF", hex_buffer);
    hex_to_float32("7F7FFFFF", &float_result);
    ASSERT_TRUE(float_equals(3.402823466e+38f, float_result, 0.0f));

    // --- Test Case: Min Normal Positive (FLT_MIN) ---
    float32_to_hex(1.175494351e-38f, hex_buffer, sizeof(hex_buffer));
    ASSERT_EQ_STR("00800000", hex_buffer);
    hex_to_float32("00800000", &float_result);
    ASSERT_TRUE(float_equals(1.175494351e-38f, float_result, 0.0f));

    // --- Test Case: Min Subnormal Positive (FLT_TRUE_MIN) ---
    float32_to_hex(1.401298464e-45f, hex_buffer, sizeof(hex_buffer));
    ASSERT_EQ_STR("00000001", hex_buffer);
    hex_to_float32("00000001", &float_result);
    ASSERT_TRUE(float_equals(1.401298464e-45f, float_result, 0.0f));

    TEST_END();
}


/**
 * @brief 主测试运行程序。
 */
int main() {
    TEST_INIT();
    
    // 运行所有测试
    test_with_vectors();
    test_boundary_cases();
    
    // 可以在这里保留一些独立的、不适合放入CSV的纯逻辑或错误处理测试
    // 例如，测试传递NULL指针等
    
    TEST_SUMMARY();
    return TEST_RETURN_CODE();
}
