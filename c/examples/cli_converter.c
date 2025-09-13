#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../src/float32_hex_converter.h"

#if defined(_MSC_VER)
#include <float.h>
#define strcasecmp _stricmp
#else
#include <strings.h>
#endif

#ifndef NAN
#define NAN (0.0f/0.0f)
#endif

#ifndef INFINITY
#define INFINITY (1.0f/0.0f)
#endif

void print_usage() {
    printf("用法:\n");
    printf("  cli_converter float2hex <浮点数值>\n");
    printf("  cli_converter hex2float <十六进制字符串>\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage();
        return 1;
    }

    const char* mode = argv[1];
    const char* value_str = argv[2];

    if (strcmp(mode, "float2hex") == 0) {
        float value;
        if (strcasecmp(value_str, "nan") == 0) {
            value = NAN;
        } else if (strcasecmp(value_str, "inf") == 0 || strcasecmp(value_str, "infinity") == 0) {
            value = INFINITY;
        } else if (strcasecmp(value_str, "-inf") == 0 || strcasecmp(value_str, "-infinity") == 0) {
            value = -INFINITY;
        } else {
            char* end;
            value = strtof(value_str, &end);
            if (end == value_str || *end != '\0') {
                fprintf(stderr, "Error: Invalid float value provided: %s\n", value_str);
                return 1;
            }
        }
        
        char hex_str[FLOAT32_HEX_BUFFER_SIZE];
        int result = float32_to_hex(value, hex_str, sizeof(hex_str));
        
        if (result == FLOAT32_HEX_SUCCESS) {
            printf("%s\n", hex_str);
            return 0;
        } else {
            fprintf(stderr, "Error: Conversion failed with code %d.\n", result);
            return 1;
        }
    } else if (strcmp(mode, "hex2float") == 0) {
        float value;
        int result = hex_to_float32(value_str, &value);
        
        if (result == FLOAT32_HEX_SUCCESS) {
            // 检查负零，printf处理它时存在问题。
            if (value == 0.0f && signbit(value)) {
                printf("-0.0\n");
            } else {
                // 使用高精度、紧凑的格式说明符以匹配Python的输出。
                printf("%.17g\n", value);
            }
            return 0;
        } else {
            fprintf(stderr, "Error: Conversion failed with code %d.\n", result);
            return 1;
        }
    } else {
        print_usage();
        return 1;
    }

    return 0;
}
