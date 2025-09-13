# Float32 Hex Converter

IEEE 754 float32与十六进制字符串相互转换工具，提供C语言和Python两种高性能实现。

## 🚀 功能特性

- **🔄 双向转换**: float32 ↔ 十六进制字符串
- **📏 IEEE 754标准**: 完全符合IEEE 754单精度浮点数标准
- **🔢 大端字节序**: 输出统一使用大端字节序格式，确保跨平台一致性
- **0️⃣ 零填充**: 自动补齐到8位十六进制字符
- **🛡️ 错误处理**: 完善的输入验证和错误处理机制

## 📁 项目结构

```
float32-hex-converter/
├── c/                          # C语言实现
│   ├── src/                   # C源代码
│   │   ├── float32_hex_converter.h
│   │   └── float32_hex_converter.c
│   ├── tests/                 # C测试用例
│   ├── examples/              # C使用示例
│   └── README.md             # C实现说明
├── python/                     # Python实现
│   ├── src/                   # Python源代码
│   │   └── float32_hex_converter/
│   ├── tests/                 # Python测试用例
│   ├── setup.py              # Python安装配置
│   └── README.md             # Python实现说明
├── test_cross_language.py     # 跨语言一致性测试
├── generate_test_data.py      # 测试数据生成器
├── setup-c.bat              # C环境设置脚本
├── setup-python.bat         # Python环境设置脚本
├── package.json              # 项目脚本配置
└── README.md                 # 本文件
```

## 🚀 快速开始 (Windows)

本项目推荐使用 `npm` 脚本来执行所有常用操作，它能自动处理环境设置。

### 环境设置

首次使用时，请在项目根目录运行以下命令来设置C和Python环境：
```bash
# 设置所有环境
npm run setup:all
```

### C语言版本

```bash
# 编译所有C语言代码 (库, 测试, 示例)
npm run c:build

# 编译并运行C语言单元测试
npm run c:test

# 编译并运行C语言示例
npm run c:examples
```

### Python版本

```bash
# 运行Python单元测试
npm run python:test

# 运行跨语言一致性测试 (依赖C编译产物)
npm run test:cross-language
```

### 运行所有测试

```bash
# 一键运行C、Python和跨语言的所有测试
npm run test:all
```

## 更多信息

关于各语言版本更详细的API说明、代码示例和错误处理，请参考其各自的文档：

- **[C语言实现文档](./c/README.md)**
- **[Python语言实现文档](./python/README.md)**

## 🧪 测试

项目提供了完整的测试能力，覆盖C、Python以及两者之间的一致性。所有测试都可通过 `npm` 脚本在项目根目录一键运行。

```bash
# 运行C语言单元测试
npm run c:test

# 运行Python单元测试
npm run python:test

# 运行跨语言一致性测试
npm run test:cross-language

# 运行所有测试
npm run test:all
```

## 🔍 技术细节

### IEEE 754 Float32 格式

```
符号位(1) | 指数位(8) | 尾数位(23)
   S     |    E      |     M
```

### 十六进制输出格式

- **长度**: 固定8个字符
- **字节序**: 大端序 (Big-Endian)
- **大小写**: 大写字母 (A-F)
- **填充**: 前导零填充

### 特殊值处理

| 值 | 十六进制表示 | 说明 |
|---|-------------|------|
| +0.0 | 00000000 | 正零 |
| -0.0 | 80000000 | 负零 |
| +∞ | 7F800000 | 正无穷 |
| -∞ | FF800000 | 负无穷 |
| NaN | 7FC00000 | 非数字 |

## 🛠️ 构建和安装

### 系统要求

**C语言版本 (Windows):**
- Visual Studio (MSVC 编译器)
- 已通过 `setup-c.bat` 脚本配置好环境

**Python版本:**
- Python 3.7+
- 已通过 `setup-python.bat` 脚本配置好环境

### 构建

本项目推荐使用根目录 `package.json` 中定义的 `npm` 脚本进行构建和测试，它会自动处理所有依赖和路径问题。

例如，要编译所有C语言产物，只需运行：
```bash
npm run c:build
```
该命令会调用 `c/build-all.bat` 脚本，使用 `cl.exe` 编译器进行编译和链接。
