import csv
import subprocess
import os
import pytest
import math
from python.src.float32_hex_converter.converter import float32_to_hex, hex_to_float32

C_CLI_EXECUTABLE = os.path.join('c', 'bin', 'cli_converter.exe')
TEST_VECTORS_CSV = os.path.join('python', 'tests', 'test_vectors.csv')

def read_test_vectors():
    """从CSV文件中读取测试向量，包括特殊值。"""
    with open(TEST_VECTORS_CSV, 'r', encoding='utf-8') as f:
        reader = csv.reader(f)
        next(reader)  # 跳过表头
        for row in reader:
            float_str, hex_str, type_str = row
            if type_str == 'nan':
                val = float('nan')
            elif type_str == 'inf':
                val = float('inf')
            elif type_str == '-inf':
                val = float('-inf')
            else:
                val = float(float_str)
            yield val, hex_str.upper()

@pytest.mark.skipif(not os.path.exists(C_CLI_EXECUTABLE), reason="C语言CLI可执行文件未找到。请先运行 'npm run c:build'。")
@pytest.mark.parametrize("float_val, original_hex", read_test_vectors())
def test_float_to_hex_cross_language(float_val, original_hex):
    """
    测试浮点数到十六进制的转换：Python的输出必须与C的输出相等。
    """
    # Python 实现
    python_hex = float32_to_hex(float_val)

    # C 实现
    # 对于NaN，其字符串表示就是'nan'
    c_input_val = 'nan' if math.isnan(float_val) else str(float_val)
    result = subprocess.run(
        [C_CLI_EXECUTABLE, 'float2hex', c_input_val],
        capture_output=True,
        text=True,
        check=True
    )
    c_hex = result.stdout.strip().upper()

    # 主要断言：Python和C是否生成完全相同的十六进制字符串？
    # 我们跳过对NaN十六进制表示的比较，因为根据设计它们可能不同。
    if not math.isnan(float_val):
        assert python_hex == c_hex

@pytest.mark.skipif(not os.path.exists(C_CLI_EXECUTABLE), reason="C语言CLI可执行文件未找到。请先运行 'npm run c:build'。")
@pytest.mark.parametrize("original_float, hex_str", read_test_vectors())
def test_hex_to_float_cross_language(original_float, hex_str):
    """
    测试十六进制到浮点数的转换：Python的输出必须与C的输出相等。
    """
    # Python 实现
    python_float = hex_to_float32(hex_str)

    # C 实现
    result = subprocess.run(
        [C_CLI_EXECUTABLE, 'hex2float', hex_str],
        capture_output=True,
        text=True,
        check=True
    )
    c_float_str = result.stdout.strip()
    c_float = float(c_float_str)

    # 处理特殊情况
    if math.isnan(original_float):
        assert math.isnan(python_float)
        assert math.isnan(c_float)
    elif math.isinf(original_float):
        assert python_float == original_float
        assert c_float == original_float
    else:
        # 对于常规数字，断言结果完全相同
        assert python_float == c_float
