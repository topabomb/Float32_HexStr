#!/usr/bin/env python3
"""
为C和Python测试生成共享的`test_vectors.csv`文件。
"""

import csv
import struct
import math
import os
import random
import sys
from typing import List, Tuple

def float_to_hex_string(f: float) -> str:
    """将float32转换为十六进制字符串（不依赖项目模块）"""
    return struct.pack('>f', f).hex().upper()

def generate_test_vectors() -> List[Tuple[str, str, str]]:
    """生成用于精度边界探测的确定性测试向量"""
    
    test_cases = [
        ("正零", "0.0"),
        ("负零", "-0.0"),
        ("壹", "1.0"),
        ("负壹", "-1.0"),
        ("正无穷", "inf"),
        ("负无穷", "-inf"),
        ("非数字", "nan"),
        ("最大正数", "3.4028235e+38"),
        ("最小负数", "-3.4028235e+38"),
        ("最小正规化正数", "1.1754944e-38"),
        ("最小正非正规化数", "1.4012985e-45"),
        ("1位小数无损正数", "838860.8"),
        ("2位小数无损正数", "83886.08"),
        ("3位小数无损正数", "8388.608"),
        ("4位小数无损正数", "838.8608"),
        ("5位小数无损正数", "83.88608"),
        ("6位小数无损正数", "8.388608"),
        ("7位小数无损正数", "0.8388608"),
        ("8位小数无损正数", "0.08388608"),
        
    ]

    


    vectors = []
    for description, float_str_val in test_cases:
        # 从可读的字符串生成float和hex
        if float_str_val in ["inf", "-inf", "nan"]:
            value = float(float_str_val)
        else:
            value = float(float_str_val)

        # 转换为单精度并生成十六进制
        hex_str = float_to_hex_string(value)
        
        # 使用原始的浮点数字符串来确保一致性
        # 唯一的例外是-0.0，Python的float('-0.0')会正确处理符号
        if description == "负零":
            final_float_str = "-0.0"
        else:
            final_float_str = float_str_val

        vectors.append((final_float_str, hex_str, description))
        
    return vectors

def save_vectors_to_csv(vectors: List[Tuple[str, str, str]], file_path: str):
    """将测试向量保存到指定的CSV文件"""
    try:
        os.makedirs(os.path.dirname(file_path), exist_ok=True)
        with open(file_path, 'w', newline='', encoding='utf-8') as f:
            writer = csv.writer(f)
            # 移除表头以兼容C语言解析器
            # writer.writerow(["float_str", "hex_string", "description"])
            writer.writerows(vectors)
        print(f"Successfully generated test vectors at: {file_path}")
    except IOError as e:
        print(f"Error writing to {file_path}: {e}")

def main():
    """主函数：生成测试数据并保存到两个目标文件"""
    print("Generating test vectors for C and Python...")
    
    # 生成测试数据
    vectors = generate_test_vectors()
    
    # 定义输出文件路径
    c_test_path = os.path.join(os.path.dirname(__file__), 'c', 'tests', 'test_vectors.csv')
    python_test_path = os.path.join(os.path.dirname(__file__), 'python', 'tests', 'test_vectors.csv')
    
    # 保存到两个文件
    save_vectors_to_csv(vectors, c_test_path)
    save_vectors_to_csv(vectors, python_test_path)
    
    print("\nTest data generation complete.")

if __name__ == "__main__":
    main()
