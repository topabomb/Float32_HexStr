#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 一个用于C语言单元测试的简易测试框架。
 */

// 测试统计信息结构体
typedef struct {
    int total_tests;          // 测试总数
    int passed_tests;         // 通过的测试数
    int failed_tests;         // 失败的测试数
    int current_test_passed;  // 当前测试是否通过的标志
} TestStats;

// 全局测试统计变量
extern TestStats g_test_stats;

// 用于控制台输出的颜色代码
#define COLOR_RED     "\x1b[31m" // 红色
#define COLOR_GREEN   "\x1b[32m" // 绿色
#define COLOR_YELLOW  "\x1b[33m" // 黄色
#define COLOR_BLUE    "\x1b[34m" // 蓝色
#define COLOR_RESET   "\x1b[0m"  // 重置颜色

/**
 * @brief 测试框架宏定义。
 */

// 初始化测试套件
#define TEST_INIT() \
    do { \
        g_test_stats.total_tests = 0; \
        g_test_stats.passed_tests = 0; \
        g_test_stats.failed_tests = 0; \
        g_test_stats.current_test_passed = 1; \
        printf(COLOR_BLUE "=== Float32 Hex Converter 测试套件 ===" COLOR_RESET "\n\n"); \
    } while(0)

// 开始一个新测试
#define TEST_START(test_name) \
    do { \
        g_test_stats.total_tests++; \
        g_test_stats.current_test_passed = 1; \
        printf(COLOR_YELLOW "正在运行: %s" COLOR_RESET "\n", test_name); \
    } while(0)

// 结束当前测试
#define TEST_END() \
    do { \
        if (g_test_stats.current_test_passed) { \
            g_test_stats.passed_tests++; \
            printf(COLOR_GREEN "  通过" COLOR_RESET "\n\n"); \
        } else { \
            g_test_stats.failed_tests++; \
            printf(COLOR_RED "  失败" COLOR_RESET "\n\n"); \
        } \
    } while(0)

// 断言：整数相等
#define ASSERT_EQ_INT(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            printf(COLOR_RED "  断言失败: 期望值 %d, 实际值 %d (行号 %d)" COLOR_RESET "\n", \
                   (expected), (actual), __LINE__); \
            g_test_stats.current_test_passed = 0; \
        } \
    } while(0)

// 断言：字符串相等
#define ASSERT_EQ_STR(expected, actual) \
    do { \
        if (strcmp((expected), (actual)) != 0) { \
            printf(COLOR_RED "  断言失败: 期望值 \"%s\", 实际值 \"%s\" (行号 %d)" COLOR_RESET "\n", \
                   (expected), (actual), __LINE__); \
            g_test_stats.current_test_passed = 0; \
        } \
    } while(0)

// 断言：浮点数近似相等
#define ASSERT_EQ_FLOAT(expected, actual, tolerance) \
    do { \
        float diff = fabsf((expected) - (actual)); \
        if (diff > (tolerance)) { \
            printf(COLOR_RED "  断言失败: 期望值 %f, 实际值 %f (差值: %f > %f) (行号 %d)" COLOR_RESET "\n", \
                   (expected), (actual), diff, (tolerance), __LINE__); \
            g_test_stats.current_test_passed = 0; \
        } \
    } while(0)

// 断言：条件为真
#define ASSERT_TRUE(condition) \
    do { \
        if (!(condition)) { \
            printf(COLOR_RED "  断言失败: 期望值为 true, 实际值为 false (行号 %d)" COLOR_RESET "\n", \
                   __LINE__); \
            g_test_stats.current_test_passed = 0; \
        } \
    } while(0)

// 断言：条件为假
#define ASSERT_FALSE(condition) \
    do { \
        if (condition) { \
            printf(COLOR_RED "  断言失败: 期望值为 false, 实际值为 true (行号 %d)" COLOR_RESET "\n", \
                   __LINE__); \
            g_test_stats.current_test_passed = 0; \
        } \
    } while(0)

// 断言：指针为NULL
#define ASSERT_NULL(ptr) \
    do { \
        if ((ptr) != NULL) { \
            printf(COLOR_RED "  断言失败: 期望值为 NULL, 实际值为非 NULL 指针 (行号 %d)" COLOR_RESET "\n", \
                   __LINE__); \
            g_test_stats.current_test_passed = 0; \
        } \
    } while(0)

// 断言：指针非NULL
#define ASSERT_NOT_NULL(ptr) \
    do { \
        if ((ptr) == NULL) { \
            printf(COLOR_RED "  断言失败: 期望值为非 NULL, 实际值为 NULL 指针 (行号 %d)" COLOR_RESET "\n", \
                   __LINE__); \
            g_test_stats.current_test_passed = 0; \
        } \
    } while(0)

// 打印测试总结
#define TEST_SUMMARY() \
    do { \
        printf(COLOR_BLUE "=== 测试总结 ===" COLOR_RESET "\n"); \
        printf("测试总数: %d\n", g_test_stats.total_tests); \
        printf(COLOR_GREEN "通过: %d" COLOR_RESET "\n", g_test_stats.passed_tests); \
        if (g_test_stats.failed_tests > 0) { \
            printf(COLOR_RED "失败: %d" COLOR_RESET "\n", g_test_stats.failed_tests); \
        } else { \
            printf("失败: 0\n"); \
        } \
        printf("\n"); \
        if (g_test_stats.failed_tests == 0) { \
            printf(COLOR_GREEN "所有测试通过!" COLOR_RESET "\n"); \
        } else { \
            printf(COLOR_RED "部分测试失败!" COLOR_RESET "\n"); \
        } \
    } while(0)

// 定义测试程序的返回码
#define TEST_RETURN_CODE() (g_test_stats.failed_tests > 0 ? 1 : 0)

/**
 * @brief 测试向量相关定义。
 */

// 测试向量结构体（简化版，无描述和分类）
typedef struct {
    char float_str[64];      // 浮点数的字符串表示
    char hex_string[16];     // 十六进制字符串
} TestVector;

/**
 * @brief 从CSV文件加载测试向量。
 * @param filename CSV文件的路径。
 * @param vectors 用于存储加载结果的 TestVector 数组。
 * @param max_vectors `vectors` 数组的最大容量。
 * @return 成功加载的向量数量。
 */
int load_test_vectors(const char* filename, TestVector* vectors, int max_vectors);

/**
 * @brief 用于测试的工具函数。
 */

/**
 * @brief 检查两个浮点数是否近似相等，能正确处理NaN和无穷大。
 */
int float_equals(float a, float b, float tolerance);

/**
 * @brief 检查一个浮点数是否为NaN。
 */
int is_nan_float(float value);

#ifdef __cplusplus
}
#endif

#endif /* TEST_FRAMEWORK_H */
