/**
 * Float32 Hex Converter - C语言基础使用示例
 * 
 * 本示例展示如何使用Float32 Hex Converter C库进行基本的转换操作
 */

#include <stdio.h>
#include <math.h>
#include <string.h>
#include "../src/float32_hex_converter.h"

void print_separator(const char* title) {
    printf("\n=== %s ===\n", title);
}

void demonstrate_float_to_hex() {
    print_separator("Float32 到十六进制转换示例");
    
    // 测试值数组
    float test_values[] = {
        0.0f, -0.0f, 1.0f, -1.0f, 0.5f, -0.5f,
        3.14159f, 2.71828f, 42.0f, -123.456f,
        1e-6f, 1e6f, INFINITY, -INFINITY, NAN
    };
    
    const char* descriptions[] = {
        "正零", "负零", "正一", "负一", "0.5", "-0.5",
        "Pi近似值", "e近似值", "42", "-123.456",
        "1e-6", "1e6", "正无穷", "负无穷", "NaN"
    };
    
    int num_tests = sizeof(test_values) / sizeof(test_values[0]);
    char hex_str[FLOAT32_HEX_BUFFER_SIZE];
    
    printf("%-15s %-15s %-10s %s\n", "描述", "Float32值", "十六进制", "状态");
    printf("%-15s %-15s %-10s %s\n", "----", "--------", "------", "----");
    
    for (int i = 0; i < num_tests; i++) {
        int result = float32_to_hex(test_values[i], hex_str, sizeof(hex_str));
        
        printf("%-15s ", descriptions[i]);
        
        // 打印float值
        if (isnan(test_values[i])) {
            printf("%-15s ", "NaN");
        } else if (isinf(test_values[i])) {
            printf("%-15s ", test_values[i] > 0 ? "Infinity" : "-Infinity");
        } else {
            printf("%-15.6f ", test_values[i]);
        }
        
        // 打印结果
        if (result == FLOAT32_HEX_SUCCESS) {
            printf("%-10s ✓\n", hex_str);
        } else {
            printf("%-10s ✗ (错误码: %d)\n", "ERROR", result);
        }
    }
}

void demonstrate_hex_to_float() {
    print_separator("十六进制到Float32转换示例");
    
    // 测试十六进制值
    const char* test_hex[] = {
        "00000000", "80000000", "3F800000", "BF800000",
        "3F000000", "40490FD0", "7F800000", "FF800000",
        "7FC00000", "1", "FF", "1234", "ABCDEF"
    };
    
    const char* descriptions[] = {
        "正零", "负零", "正一", "负一",
        "0.5", "Pi近似", "正无穷", "负无穷",
        "NaN", "短十六进制1", "短十六进制FF", "短十六进制1234", "短十六进制ABCDEF"
    };
    
    int num_tests = sizeof(test_hex) / sizeof(test_hex[0]);
    float value;
    
    printf("%-15s %-10s %-20s %s\n", "描述", "十六进制", "Float32值", "状态");
    printf("%-15s %-10s %-20s %s\n", "----", "------", "--------", "----");
    
    for (int i = 0; i < num_tests; i++) {
        int result = hex_to_float32(test_hex[i], &value);
        
        printf("%-15s %-10s ", descriptions[i], test_hex[i]);
        
        if (result == FLOAT32_HEX_SUCCESS) {
            if (isnan(value)) {
                printf("%-20s ✓\n", "NaN");
            } else if (isinf(value)) {
                printf("%-20s ✓\n", value > 0 ? "Infinity" : "-Infinity");
            } else {
                printf("%-20.9g ✓\n", value);
            }
        } else {
            printf("%-20s ✗ (错误码: %d)\n", "ERROR", result);
        }
    }
}

void demonstrate_error_handling() {
    print_separator("错误处理示例");
    
    char hex_str[FLOAT32_HEX_BUFFER_SIZE];
    float value;
    int result;
    
    printf("测试各种错误情况:\n\n");
    
    // 测试NULL指针
    printf("1. NULL指针测试:\n");
    result = float32_to_hex(1.0f, NULL, sizeof(hex_str));
    printf("   float32_to_hex(1.0f, NULL, %zu) = %d ", sizeof(hex_str), result);
    printf("(%s)\n", result == FLOAT32_HEX_ERROR_NULL_POINTER ? "✓ 正确检测到NULL指针" : "✗ 错误");
    
    // 测试缓冲区太小
    printf("\n2. 缓冲区太小测试:\n");
    result = float32_to_hex(1.0f, hex_str, 5);  // 需要至少9字节
    printf("   float32_to_hex(1.0f, buffer, 5) = %d ", result);
    printf("(%s)\n", result == FLOAT32_HEX_ERROR_BUFFER_TOO_SMALL ? "✓ 正确检测到缓冲区太小" : "✗ 错误");
    
    // 测试空字符串
    printf("\n3. 空字符串测试:\n");
    result = hex_to_float32("", &value);
    printf("   hex_to_float32(\"\", &value) = %d ", result);
    printf("(%s)\n", result == FLOAT32_HEX_ERROR_EMPTY_STRING ? "✓ 正确检测到空字符串" : "✗ 错误");
    
    // 测试无效十六进制字符
    printf("\n4. 无效十六进制字符测试:\n");
    result = hex_to_float32("3G800000", &value);
    printf("   hex_to_float32(\"3G800000\", &value) = %d ", result);
    printf("(%s)\n", result == FLOAT32_HEX_ERROR_INVALID_HEX ? "✓ 正确检测到无效字符" : "✗ 错误");
    
    // 测试过长字符串
    printf("\n5. 过长字符串测试:\n");
    result = hex_to_float32("123456789", &value);
    printf("   hex_to_float32(\"123456789\", &value) = %d ", result);
    printf("(%s)\n", result == FLOAT32_HEX_ERROR_INVALID_HEX ? "✓ 正确检测到过长字符串" : "✗ 错误");
}

void demonstrate_roundtrip_conversion() {
    print_separator("往返转换示例");
    
    float original_values[] = {
        0.0f, 1.0f, -1.0f, 3.14159f, 2.71828f, 42.0f, -123.456f
    };
    
    int num_values = sizeof(original_values) / sizeof(original_values[0]);
    char hex_str[FLOAT32_HEX_BUFFER_SIZE];
    float converted_value;
    
    printf("%-15s %-10s %-15s %-10s\n", "原始值", "十六进制", "转换后值", "状态");
    printf("%-15s %-10s %-15s %-10s\n", "-----", "------", "-------", "----");
    
    for (int i = 0; i < num_values; i++) {
        // 第一步：float -> hex
        int result1 = float32_to_hex(original_values[i], hex_str, sizeof(hex_str));
        if (result1 != FLOAT32_HEX_SUCCESS) {
            printf("%-15.6f %-10s %-15s ✗\n", original_values[i], "ERROR", "ERROR");
            continue;
        }
        
        // 第二步：hex -> float
        int result2 = hex_to_float32(hex_str, &converted_value);
        if (result2 != FLOAT32_HEX_SUCCESS) {
            printf("%-15.6f %-10s %-15s ✗\n", original_values[i], hex_str, "ERROR");
            continue;
        }
        
        // 检查精度
        float diff = fabsf(original_values[i] - converted_value);
        int precision_ok = (diff < 1e-6f) || (original_values[i] == 0.0f && converted_value == 0.0f);
        
        printf("%-15.6f %-10s %-15.6f %s\n", 
               original_values[i], hex_str, converted_value,
               precision_ok ? "✓" : "⚠");
    }
}

void demonstrate_utility_functions() {
    print_separator("工具函数示例");
    
    printf("测试validate_hex_string函数:\n");
    const char* test_strings[] = {
        "3F800000", "abcdef12", "1", "3G800000", "", "123456789"
    };
    
    int num_strings = sizeof(test_strings) / sizeof(test_strings[0]);
    
    for (int i = 0; i < num_strings; i++) {
        int result = validate_hex_string(test_strings[i]);
        printf("  validate_hex_string(\"%s\") = %d ", test_strings[i], result);
        
        if (result == FLOAT32_HEX_SUCCESS) {
            printf("(✓ 有效)\n");
        } else {
            printf("(✗ 无效 - ");
            switch (result) {
                case FLOAT32_HEX_ERROR_NULL_POINTER:
                    printf("NULL指针");
                    break;
                case FLOAT32_HEX_ERROR_EMPTY_STRING:
                    printf("空字符串");
                    break;
                case FLOAT32_HEX_ERROR_INVALID_HEX:
                    printf("无效十六进制");
                    break;
                default:
                    printf("未知错误");
                    break;
            }
            printf(")\n");
        }
    }
    
    printf("\n测试pad_hex_string函数:\n");
    char test_pad[] = "1234";
    printf("  原始字符串: \"%s\"\n", test_pad);
    pad_hex_string(test_pad, 8);
    printf("  填充后字符串: \"%s\"\n", test_pad);
}

int main() {
    printf("Float32 Hex Converter - C语言使用示例\n");
    printf("=====================================\n");
    
    // 运行各种示例
    demonstrate_float_to_hex();
    demonstrate_hex_to_float();
    demonstrate_error_handling();
    demonstrate_roundtrip_conversion();
    demonstrate_utility_functions();
    
    print_separator("示例完成");
    printf("所有示例已运行完成！\n");
    printf("\n编译命令:\n");
    printf("  gcc -std=c99 -I../src example_basic.c ../src/float32_hex_converter.c -lm -o example_basic\n");
    printf("\n运行命令:\n");
    printf("  ./example_basic\n");
    
    return 0;
}
