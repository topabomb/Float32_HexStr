# Float32 Hex Converter - C Implementation

C语言实现的IEEE 754 float32与十六进制字符串相互转换库。

## 目录结构

```
c/
├── src/                    # 源代码
├── tests/                  # 测试用例
├── examples/               # 使用示例
├── bin/                    # 编译最终产物 (自动生成)
├── build-all.bat          # 编译所有内容的脚本
├── test.bat               # 编译并运行测试的脚本
├── example.bat            # 编译并运行示例的脚本
└── README.md              # 本文件
```
*注：编译过程中生成的 `obj/` 临时目录已被 `.gitignore` 忽略，不会显示在目录中。*

## 构建、测试和运行 (Windows)

C 语言部分的构建、测试和示例运行已经通过一系列模块化的批处理脚本实现自动化。

### 通过 NPM 脚本 (推荐)

最简单的方式是使用项目根目录 `package.json` 中定义的 `npm` 脚本。

```bash
# 仅编译所有 C 语言代码
npm run c:build

# 编译并运行单元测试
npm run c:test

# 编译并运行所有示例
npm run c:examples

# 清理所有 C 语言编译产物 (bin/ 和 obj/ 目录)
npm run c:clean
```

### 手动执行脚本

你也可以进入 `c` 目录手动执行脚本。执行前，请确保已在项目根目录运行过 `setup-c.bat` 来初始化编译环境。

```bash
# 进入 C 语言目录
cd c

# 仅编译所有内容
call build-all.bat

# 编译并运行测试
call test.bat

# 编译并运行示例
call example.bat
```

## API 使用

```c
#include "float32_hex_converter.h"

// Float32 转十六进制
float value = 3.14159f;
char hex_str[FLOAT32_HEX_BUFFER_SIZE];
int result = float32_to_hex(value, hex_str, sizeof(hex_str));

// 十六进制转 Float32
const char* hex = "40490FDB";
float converted_value;
int result = hex_to_float32(hex, &converted_value);
```

### 关于缓冲区大小的约定

`float32_to_hex` 函数的 `buffer_size` 参数用于确保内存安全。

- **推荐值**: 常量 `FLOAT32_HEX_BUFFER_SIZE` 的值被定义为 **9**。这是存储8个十六进制字符和1个字符串结束符 `\0` 所需的最小安全大小。我们强烈建议使用此常量来声明您的缓冲区。
- **如果 `buffer_size` < 9**: 函数将不会执行任何操作，并返回错误码 `FLOAT32_HEX_ERROR_BUFFER_TOO_SMALL`，以防止缓冲区溢出。
- **如果 `buffer_size` >= 9**: 函数将成功执行转换，并将结果写入您提供的缓冲区。

## 错误码

- `FLOAT32_HEX_SUCCESS` (0): 成功
- `FLOAT32_HEX_ERROR_NULL_POINTER` (-1): 空指针错误
- `FLOAT32_HEX_ERROR_BUFFER_TOO_SMALL` (-2): 缓冲区太小
- `FLOAT32_HEX_ERROR_INVALID_HEX` (-3): 无效的十六进制字符
- `FLOAT32_HEX_ERROR_EMPTY_STRING` (-4): 空字符串
