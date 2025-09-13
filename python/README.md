# Float32 Hex Converter - Python Implementation

Python实现的IEEE 754 float32与十六进制字符串相互转换库。

## 目录结构

```
python/
├── src/
│   └── float32_hex_converter/
│       ├── __init__.py
│       └── converter.py
├── tests/                  # 测试用例
├── requirements.txt        # 依赖
├── setup.py               # 安装配置
└── README.md              # 本文件
```

## 安装

首先，请确保您已在项目根目录设置好Python环境：
```bash
# 在项目根目录运行
setup-python.bat
```

然后，您可以通过pip在编辑模式下安装此包：
```bash
# 进入python目录
cd python
pip install -e .
```

## API 使用

### 基础转换

```python
from float32_hex_converter import float32_to_hex, hex_to_float32

# Float32 -> 十六进制
# 注意：实际的转换结果取决于浮点数的精确二进制表示
hex_str = float32_to_hex(3.14159)
print(f"3.14159 -> {hex_str}")
# 输出: 3.14159 -> 40490FDB

# 十六进制 -> Float32
value = hex_to_float32("40490FDB")
print(f"'40490FDB' -> {value}")
# 输出: '40490FDB' -> 3.141590118408203

# 库能够自动处理大小写和填充
value_from_lowercase = hex_to_float32("40490fdb")
print(f"'40490fdb' -> {value_from_lowercase}")
# 输出: '40490fdb' -> 3.141590118408203
```

### 特殊值处理

```python
# 正无穷
inf_hex = float32_to_hex(float('inf'))
print(f"Infinity -> {inf_hex}")
# 输出: Infinity -> 7F800000

inf_val = hex_to_float32("7F800000")
print(f"'7F800000' -> {inf_val}")
# 输出: '7F800000' -> inf

# NaN (非数字)
nan_hex = float32_to_hex(float('nan'))
print(f"NaN -> {nan_hex}")
# 输出: NaN -> 7FC00000

nan_val = hex_to_float32("7FC00000")
print(f"'7FC00000' -> {nan_val}")
# 输出: '7FC00000' -> nan
```

### 异常处理

当输入无效时，库会抛出特定的异常，方便您进行错误处理。

```python
from float32_hex_converter import hex_to_float32, InvalidHexStringError, EmptyStringError

try:
    # 尝试转换一个无效的十六进制字符串
    hex_to_float32("INVALID_HEX")
except InvalidHexStringError as e:
    print(f"捕获到错误: {e}")
    # 输出: 捕获到错误: Invalid hexadecimal character: 'I' at position 0

try:
    # 尝试转换一个空字符串
    hex_to_float32("")
except EmptyStringError as e:
    print(f"捕获到错误: {e}")
    # 输出: 捕获到错误: Input string cannot be empty
```

## 测试

项目提供了全面的测试套件。推荐使用根目录的NPM脚本来运行测试，它能确保所有依赖都已正确安装。

```bash
# 在项目根目录运行Python单元测试
npm run python:test

# 运行包括C、Python和跨语言在内的所有测试
npm run test:all
```
