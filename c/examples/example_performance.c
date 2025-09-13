/**
 * Float32 Hex Converter - C语言性能测试示例
 * 
 * 本示例展示如何测试Float32 Hex Converter C库的性能
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include "../src/float32_hex_converter.h"

#define PERFORMANCE_TEST_COUNT 100000
#define WARMUP_COUNT 1000

typedef struct {
    double total_time;
    int successful_operations;
    int failed_operations;
    double operations_per_second;
} PerformanceResult;

void print_separator(const char* title) {
    printf("\n=== %s ===\n", title);
}

double get_time_diff(clock_t start, clock_t end) {
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}

void print_performance_result(const char* test_name, PerformanceResult* result) {
    printf("\n%s 性能测试结果:\n", test_name);
    printf("  总时间: %.6f 秒\n", result->total_time);
    printf("  成功操作: %d\n", result->successful_operations);
    printf("  失败操作: %d\n", result->failed_operations);
    printf("  操作/秒: %.0f\n", result->operations_per_second);
    printf("  平均每次操作: %.2f 微秒\n", (result->total_time * 1000000) / (result->successful_operations + result->failed_operations));
}

PerformanceResult test_float32_to_hex_performance() {
    print_separator("Float32 到十六进制转换性能测试");
    
    PerformanceResult result = {0};
    char hex_str[FLOAT32_HEX_BUFFER_SIZE];
    
    // 生成测试数据
    printf("生成 %d 个测试值...\n", PERFORMANCE_TEST_COUNT);
    float* test_values = malloc(PERFORMANCE_TEST_COUNT * sizeof(float));
    if (!test_values) {
        printf("内存分配失败!\n");
        return result;
    }
    
    srand((unsigned int)time(NULL));
    for (int i = 0; i < PERFORMANCE_TEST_COUNT; i++) {
        // 生成各种范围的随机值
        int range_type = rand() % 4;
        switch (range_type) {
            case 0: // 小值
                test_values[i] = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
                break;
            case 1: // 中等值
                test_values[i] = ((float)rand() / RAND_MAX) * 2000.0f - 1000.0f;
                break;
            case 2: // 大值
                test_values[i] = ((float)rand() / RAND_MAX) * 2e6f - 1e6f;
                break;
            case 3: // 特殊值
                if (i % 10 == 0) test_values[i] = 0.0f;
                else if (i % 10 == 1) test_values[i] = -0.0f;
                else if (i % 10 == 2) test_values[i] = INFINITY;
                else if (i % 10 == 3) test_values[i] = -INFINITY;
                else if (i % 10 == 4) test_values[i] = NAN;
                else test_values[i] = ((float)rand() / RAND_MAX) * 100.0f;
                break;
        }
    }
    
    // 预热
    printf("预热 %d 次操作...\n", WARMUP_COUNT);
    for (int i = 0; i < WARMUP_COUNT; i++) {
        float32_to_hex(test_values[i % PERFORMANCE_TEST_COUNT], hex_str, sizeof(hex_str));
    }
    
    // 性能测试
    printf("开始性能测试 (%d 次操作)...\n", PERFORMANCE_TEST_COUNT);
    clock_t start_time = clock();
    
    for (int i = 0; i < PERFORMANCE_TEST_COUNT; i++) {
        int res = float32_to_hex(test_values[i], hex_str, sizeof(hex_str));
        if (res == FLOAT32_HEX_SUCCESS) {
            result.successful_operations++;
        } else {
            result.failed_operations++;
        }
    }
    
    clock_t end_time = clock();
    result.total_time = get_time_diff(start_time, end_time);
    result.operations_per_second = (result.successful_operations + result.failed_operations) / result.total_time;
    
    free(test_values);
    return result;
}

PerformanceResult test_hex_to_float32_performance() {
    print_separator("十六进制到Float32转换性能测试");
    
    PerformanceResult result = {0};
    float value;
    
    // 生成测试数据
    printf("生成 %d 个测试十六进制值...\n", PERFORMANCE_TEST_COUNT);
    char (*test_hex)[FLOAT32_HEX_BUFFER_SIZE] = malloc(PERFORMANCE_TEST_COUNT * FLOAT32_HEX_BUFFER_SIZE);
    if (!test_hex) {
        printf("内存分配失败!\n");
        return result;
    }
    
    srand((unsigned int)time(NULL));
    for (int i = 0; i < PERFORMANCE_TEST_COUNT; i++) {
        // 生成随机的8位十六进制字符串
        for (int j = 0; j < 8; j++) {
            int digit = rand() % 16;
            test_hex[i][j] = (char)((digit < 10) ? ('0' + digit) : ('A' + digit - 10));
        }
        test_hex[i][8] = '\0';
    }
    
    // 预热
    printf("预热 %d 次操作...\n", WARMUP_COUNT);
    for (int i = 0; i < WARMUP_COUNT; i++) {
        hex_to_float32(test_hex[i % PERFORMANCE_TEST_COUNT], &value);
    }
    
    // 性能测试
    printf("开始性能测试 (%d 次操作)...\n", PERFORMANCE_TEST_COUNT);
    clock_t start_time = clock();
    
    for (int i = 0; i < PERFORMANCE_TEST_COUNT; i++) {
        int res = hex_to_float32(test_hex[i], &value);
        if (res == FLOAT32_HEX_SUCCESS) {
            result.successful_operations++;
        } else {
            result.failed_operations++;
        }
    }
    
    clock_t end_time = clock();
    result.total_time = get_time_diff(start_time, end_time);
    result.operations_per_second = (result.successful_operations + result.failed_operations) / result.total_time;
    
    free(test_hex);
    return result;
}

PerformanceResult test_roundtrip_performance() {
    print_separator("往返转换性能测试");
    
    PerformanceResult result = {0};
    char hex_str[FLOAT32_HEX_BUFFER_SIZE];
    float converted_value;
    
    // 生成测试数据
    printf("生成 %d 个测试值进行往返转换...\n", PERFORMANCE_TEST_COUNT / 2);
    float* test_values = malloc((PERFORMANCE_TEST_COUNT / 2) * sizeof(float));
    if (!test_values) {
        printf("内存分配失败!\n");
        return result;
    }
    
    srand((unsigned int)time(NULL));
    for (int i = 0; i < PERFORMANCE_TEST_COUNT / 2; i++) {
        test_values[i] = ((float)rand() / RAND_MAX) * 2000.0f - 1000.0f;
    }
    
    // 预热
    printf("预热 %d 次往返转换...\n", WARMUP_COUNT / 2);
    for (int i = 0; i < WARMUP_COUNT / 2; i++) {
        float32_to_hex(test_values[i % (PERFORMANCE_TEST_COUNT / 2)], hex_str, sizeof(hex_str));
        hex_to_float32(hex_str, &converted_value);
    }
    
    // 性能测试
    printf("开始往返转换性能测试 (%d 次往返)...\n", PERFORMANCE_TEST_COUNT / 2);
    clock_t start_time = clock();
    
    for (int i = 0; i < PERFORMANCE_TEST_COUNT / 2; i++) {
        int res1 = float32_to_hex(test_values[i], hex_str, sizeof(hex_str));
        int res2 = hex_to_float32(hex_str, &converted_value);
        
        if (res1 == FLOAT32_HEX_SUCCESS && res2 == FLOAT32_HEX_SUCCESS) {
            result.successful_operations++;
        } else {
            result.failed_operations++;
        }
    }
    
    clock_t end_time = clock();
    result.total_time = get_time_diff(start_time, end_time);
    result.operations_per_second = (result.successful_operations + result.failed_operations) / result.total_time;
    
    free(test_values);
    return result;
}

void test_memory_usage() {
    print_separator("内存使用测试");
    
    printf("测试库的内存使用情况:\n");
    printf("  FLOAT32_HEX_BUFFER_SIZE: %d 字节\n", FLOAT32_HEX_BUFFER_SIZE);
    printf("  推荐缓冲区大小: %d 字节\n", FLOAT32_HEX_BUFFER_SIZE);
    
    // 测试大量转换的内存稳定性
    printf("\n测试内存稳定性 (连续 %d 次转换)...\n", PERFORMANCE_TEST_COUNT);
    
    char hex_str[FLOAT32_HEX_BUFFER_SIZE];
    float value;
    int success_count = 0;
    
    clock_t start_time = clock();
    
    for (int i = 0; i < PERFORMANCE_TEST_COUNT; i++) {
        float test_val = (float)i / 1000.0f;
        
        if (float32_to_hex(test_val, hex_str, sizeof(hex_str)) == FLOAT32_HEX_SUCCESS) {
            if (hex_to_float32(hex_str, &value) == FLOAT32_HEX_SUCCESS) {
                success_count++;
            }
        }
        
        // 每10000次操作报告一次进度
        if ((i + 1) % 10000 == 0) {
            printf("  完成 %d 次操作...\n", i + 1);
        }
    }
    
    clock_t end_time = clock();
    double total_time = get_time_diff(start_time, end_time);
    
    printf("内存稳定性测试完成:\n");
    printf("  成功转换: %d / %d\n", success_count, PERFORMANCE_TEST_COUNT);
    printf("  总时间: %.3f 秒\n", total_time);
    printf("  平均速度: %.0f 往返转换/秒\n", success_count / total_time);
}

void compare_with_standard_library() {
    print_separator("与标准库性能比较");
    
    const int test_count = 50000;
    printf("比较我们的实现与标准库sprintf的性能 (%d 次操作)...\n", test_count);
    
    float* test_values = malloc(test_count * sizeof(float));
    if (!test_values) {
        printf("内存分配失败!\n");
        return;
    }
    
    // 生成测试数据
    srand((unsigned int)time(NULL));
    for (int i = 0; i < test_count; i++) {
        test_values[i] = ((float)rand() / RAND_MAX) * 2000.0f - 1000.0f;
    }
    
    // 测试我们的实现
    char hex_str[FLOAT32_HEX_BUFFER_SIZE];
    clock_t start_time = clock();
    
    for (int i = 0; i < test_count; i++) {
        float32_to_hex(test_values[i], hex_str, sizeof(hex_str));
    }
    
    clock_t end_time = clock();
    double our_time = get_time_diff(start_time, end_time);
    
    // 测试标准库实现（模拟）
    char sprintf_buffer[32];
    start_time = clock();
    
    for (int i = 0; i < test_count; i++) {
        union { float f; unsigned int i; } u;
        u.f = test_values[i];
        sprintf(sprintf_buffer, "%08X", u.i);
    }
    
    end_time = clock();
    double sprintf_time = get_time_diff(start_time, end_time);
    
    printf("性能比较结果:\n");
    printf("  我们的实现: %.6f 秒 (%.0f 操作/秒)\n", our_time, test_count / our_time);
    printf("  标准库方法: %.6f 秒 (%.0f 操作/秒)\n", sprintf_time, test_count / sprintf_time);
    printf("  性能比率: %.2fx %s\n", 
           our_time < sprintf_time ? sprintf_time / our_time : our_time / sprintf_time,
           our_time < sprintf_time ? "(我们更快)" : "(标准库更快)");
    
    free(test_values);
}

int main() {
    printf("Float32 Hex Converter - C语言性能测试示例\n");
    printf("=========================================\n");
    printf("测试配置:\n");
    printf("  主要测试次数: %d\n", PERFORMANCE_TEST_COUNT);
    printf("  预热次数: %d\n", WARMUP_COUNT);
    printf("  编译器: %s\n", 
#ifdef __GNUC__
           "GCC"
#elif defined(_MSC_VER)
           "MSVC"
#else
           "Unknown"
#endif
    );
    
    // 运行性能测试
    PerformanceResult float_to_hex_result = test_float32_to_hex_performance();
    print_performance_result("Float32 到十六进制", &float_to_hex_result);
    
    PerformanceResult hex_to_float_result = test_hex_to_float32_performance();
    print_performance_result("十六进制到Float32", &hex_to_float_result);
    
    PerformanceResult roundtrip_result = test_roundtrip_performance();
    print_performance_result("往返转换", &roundtrip_result);
    
    // 内存使用测试
    test_memory_usage();
    
    // 与标准库比较
    compare_with_standard_library();
    
    print_separator("性能测试完成");
    printf("所有性能测试已完成！\n");
    
    return 0;
}
