#!/usr/bin/env python3
"""
Float32 Hex Converter Python Implementation Tests

使用unittest框架测试Python实现的正确性
"""

import unittest
import csv
import math
import sys
import os
from typing import List, Dict, Any, Optional

# 添加源代码路径
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..', 'src'))

from src.float32_hex_converter import (
    float32_to_hex, hex_to_float32,
    Float32HexConverter,
    Float32HexError, InvalidHexStringError, EmptyStringError, BufferTooSmallError
)


class TestFloat32HexConverter(unittest.TestCase):
    """Float32 Hex Converter测试类"""
    
    def setUp(self):
        """测试前的设置"""
        self.test_vectors = self._load_test_vectors()
        self.tolerance = 1e-5  # 调整容差以适应float32精度限制
    
    def _load_test_vectors(self) -> Dict[str, Any]:
        """从CSV文件加载测试向量数据"""
        vectors = {"test_cases": {"from_csv": []}}
        csv_file_path = os.path.join(os.path.dirname(__file__), 'test_vectors.csv')

        try:
            with open(csv_file_path, 'r', encoding='utf-8') as f:
                reader = csv.reader(f)
                # CSV文件现在没有表头，并且列顺序是: float_str, hex, description
                for row in reader:
                    if len(row) == 3:
                        vectors["test_cases"]["from_csv"].append({
                            "float_str": row[0],
                            "hex": row[1],
                            "description": row[2]
                        })
        except (IOError, csv.Error) as e:
            print(f"Warning: Could not load test vectors from CSV: {e}")
            # 提供备用数据以防文件读取失败
            return self._get_fallback_test_vectors()
            
        # 为错误处理测试添加硬编码用例
        vectors["test_cases"]["error_cases"] = [
            {"description": "Empty string", "hex": "", "expected_error": "EmptyStringError"},
            {"description": "Too long", "hex": "123456789", "expected_error": "InvalidHexStringError"},
            {"description": "Invalid char", "hex": "40490FG0", "expected_error": "InvalidHexStringError"}
        ]
        return vectors

    def _get_fallback_test_vectors(self) -> Dict[str, Any]:
        """如果CSV加载失败，返回基本的硬编码测试数据"""
        return {
            "test_cases": {
                "from_csv": [
                    {"description": "Pi", "float_str": "3.14159", "hex": "40490FD0"},
                    {"description": "One", "float_str": "1.0", "hex": "3F800000"},
                ],
                "error_cases": [
                    {"description": "Empty string", "hex": "", "expected_error": "EmptyStringError"},
                    {"description": "Invalid char", "hex": "40490FG0", "expected_error": "InvalidHexStringError"}
                ]
            }
        }
    
    def _float_equals(self, a: float, b: float, rel_tol: float = 1e-5, abs_tol: float = 1e-5) -> bool:
        """
        比较两个浮点数是否相等（考虑特殊值），结合相对和绝对容差。
        """
        # 处理特殊值
        if math.isnan(a) and math.isnan(b):
            return True
        if math.isinf(a) and math.isinf(b):
            return math.copysign(1, a) == math.copysign(1, b)
        
        # 使用math.isclose进行健壮的比较
        return math.isclose(a, b, rel_tol=rel_tol, abs_tol=abs_tol)
    
    def _get_special_float(self, value_str: str) -> float:
        """将字符串转换为特殊浮点值"""
        if value_str == "inf":
            return float('inf')
        elif value_str == "-inf":
            return float('-inf')
        elif value_str == "nan":
            return float('nan')
        else:
            return float(value_str)


class TestFloat32ToHex(TestFloat32HexConverter):
    """测试float32_to_hex函数"""

    def test_conversion_with_vectors(self):
        """使用CSV向量测试转换"""
        test_cases = self.test_vectors["test_cases"]["from_csv"]
        
        for case in test_cases:
            with self.subTest(case=case["description"]):
                original_float = self._get_special_float(case["float_str"])
                
                result = float32_to_hex(original_float)
                
                # 对NaN进行特殊处理，因为其十六进制表示不唯一
                if math.isnan(original_float):
                    self.assertTrue(result.startswith('7F') or result.startswith('FF'))
                else:
                    self.assertEqual(result, case["hex"])
    
    def test_precision_and_format(self):
        """测试精度和格式"""
        # 测试结果总是8个字符
        result = float32_to_hex(1.0)
        self.assertEqual(len(result), 8)
        
        # 测试结果总是大写
        result = float32_to_hex(3.14159)
        self.assertTrue(result.isupper())
        
        # 测试小数值的零填充
        result = float32_to_hex(1e-40)  # 很小的值
        self.assertEqual(len(result), 8)
        self.assertTrue(all(c in '0123456789ABCDEF' for c in result))
    
    def test_type_validation(self):
        """测试类型验证"""
        # 测试无效类型
        with self.assertRaises(TypeError):
            float32_to_hex("not a number") # type: ignore
        
        with self.assertRaises(TypeError):
            float32_to_hex(None) # type: ignore
        
        with self.assertRaises(TypeError):
            float32_to_hex([1, 2, 3]) # type: ignore
        
        # 测试有效类型
        self.assertIsInstance(float32_to_hex(1), str)
        self.assertIsInstance(float32_to_hex(1.0), str)
        self.assertIsInstance(float32_to_hex(True), str)  # bool是int的子类


class TestHexToFloat32(TestFloat32HexConverter):
    """测试hex_to_float32函数"""

    def test_conversion_with_vectors(self):
        """使用CSV向量测试转换"""
        test_cases = self.test_vectors["test_cases"]["from_csv"]
        
        for case in test_cases:
            with self.subTest(case=case["description"]):
                result = hex_to_float32(case["hex"])
                expected = self._get_special_float(case["float_str"])
                
                self.assertTrue(self._float_equals(result, expected))
    
    def test_hex_formats(self):
        """测试各种十六进制格式"""
        # 测试短十六进制字符串（应该自动填充）
        result = hex_to_float32("1")
        self.assertIsInstance(result, float)
        
        result = hex_to_float32("3F80")
        self.assertIsInstance(result, float)
        
        # 测试小写
        result1 = hex_to_float32("3f800000")
        result2 = hex_to_float32("3F800000")
        self.assertTrue(self._float_equals(result1, result2))
        
        # 测试混合大小写
        result = hex_to_float32("3F800000")
        self.assertTrue(self._float_equals(result, 1.0))
    
    def test_error_handling(self):
        """测试错误处理"""
        error_cases = self.test_vectors["test_cases"]["error_cases"]
        
        for case in error_cases:
            with self.subTest(case=case["description"]):
                expected_error = case["expected_error"]
                
                if expected_error == "EmptyStringError":
                    with self.assertRaises(EmptyStringError):
                        hex_to_float32(case["hex"])
                elif expected_error == "InvalidHexStringError":
                    with self.assertRaises(InvalidHexStringError):
                        hex_to_float32(case["hex"])
    
    def test_type_validation(self):
        """测试类型验证"""
        # 测试无效类型
        with self.assertRaises(TypeError):
            hex_to_float32(123) # type: ignore
        
        with self.assertRaises(TypeError):
            hex_to_float32(None) # type: ignore
        
        with self.assertRaises(TypeError):
            hex_to_float32(['3', 'F', '8']) # type: ignore
        
        # 测试有效类型
        self.assertIsInstance(hex_to_float32("3F800000"), float)


class TestUtilityFunctions(TestFloat32HexConverter):
    """测试工具函数"""
    
    def test_converter_class_methods(self):
        """测试转换器类的静态方法"""
        # 测试类方法与模块函数的一致性
        test_value = 3.14159
        
        result1 = float32_to_hex(test_value)
        result2 = Float32HexConverter.float32_to_hex(test_value)
        self.assertEqual(result1, result2)
        
        hex_str = "40490FD0"
        result3 = hex_to_float32(hex_str)
        result4 = Float32HexConverter.hex_to_float32(hex_str)
        self.assertTrue(self._float_equals(result3, result4))
