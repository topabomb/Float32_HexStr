"""
Float32 Hex Converter - Python Implementation

IEEE 754 float32与十六进制字符串相互转换的Python实现。
"""

import struct
from typing import Union


class Float32HexError(Exception):
    """Float32 hex conversion error base class"""
    pass


class InvalidHexStringError(Float32HexError):
    """Invalid hexadecimal string error"""
    pass


class EmptyStringError(Float32HexError):
    """Empty string error"""
    pass


class BufferTooSmallError(Float32HexError):
    """Buffer too small error (for C compatibility)"""
    pass


class Float32HexConverter:
    """
    IEEE 754 float32与十六进制字符串转换器
    """
    
    HEX_STRING_LENGTH = 8
    
    @staticmethod
    def float32_to_hex(value: float) -> str:
        """
        将float32值转换为8字符十六进制字符串
        
        Args:
            value: 要转换的float32值
            
        Returns:
            8字符大写十六进制字符串
            
        Raises:
            TypeError: 如果输入不是数字类型
        """
        if not isinstance(value, (int, float)):
            raise TypeError("Input must be a number")
        
        # 将Python float转换为IEEE 754 float32格式（大端序）
        # struct.pack会自动处理特殊值（NaN, Infinity, 零值）
        try:
            packed = struct.pack('>f', float(value))
        except (OverflowError, ValueError) as e:
            # 处理超出float32范围的值
            if value == float('inf'):
                packed = struct.pack('>f', float('inf'))
            elif value == float('-inf'):
                packed = struct.pack('>f', float('-inf'))
            elif str(value).lower() == 'nan':
                packed = struct.pack('>f', float('nan'))
            else:
                raise ValueError(f"Cannot convert value to float32: {e}")
        
        # 转换为十六进制字符串（大写）
        hex_str = packed.hex().upper()
        
        return hex_str
    
    @staticmethod
    def hex_to_float32(hex_str: str) -> float:
        """
        将8字符十六进制字符串转换为float32值
        
        Args:
            hex_str: 十六进制字符串（1-8字符）
            
        Returns:
            转换后的float32值
            
        Raises:
            EmptyStringError: 如果输入为空字符串
            InvalidHexStringError: 如果输入包含无效的十六进制字符
            TypeError: 如果输入不是字符串类型
        """
        if not isinstance(hex_str, str):
            raise TypeError("Input must be a string")
        
        # 去除可能的空白字符
        hex_str = hex_str.strip()
        
        if len(hex_str) == 0:
            raise EmptyStringError("Input string cannot be empty")
        
        # 验证十六进制字符串
        Float32HexConverter._validate_hex_string(hex_str)
        
        # 填充到8字符
        padded_hex = Float32HexConverter._pad_hex_string(hex_str)
        
        # 转换十六进制字符串为字节
        try:
            packed = bytes.fromhex(padded_hex)
        except ValueError as e:
            raise InvalidHexStringError(f"Invalid hexadecimal string: {e}")
        
        # 确保字节长度正确
        if len(packed) != 4:
            raise InvalidHexStringError(f"Invalid byte length: expected 4, got {len(packed)}")
        
        # 解包为float32（大端序）
        # struct.unpack会自动处理特殊值（NaN, Infinity等）
        try:
            value = struct.unpack('>f', packed)[0]
        except struct.error as e:
            raise InvalidHexStringError(f"Failed to unpack float32: {e}")
        
        return value
    
    @staticmethod
    def _validate_hex_string(hex_str: str) -> None:
        """
        验证十六进制字符串格式
        
        Args:
            hex_str: 要验证的字符串
            
        Raises:
            InvalidHexStringError: 如果字符串包含无效字符或长度超限
        """
        if len(hex_str) > Float32HexConverter.HEX_STRING_LENGTH:
            raise InvalidHexStringError(
                f"Hex string too long: {len(hex_str)} characters > {Float32HexConverter.HEX_STRING_LENGTH} maximum"
            )
        
        # 检查每个字符是否为有效的十六进制字符
        invalid_chars = []
        for i, char in enumerate(hex_str):
            if not char.isdigit() and char.upper() not in 'ABCDEF':
                invalid_chars.append(f"'{char}' at position {i}")
        
        if invalid_chars:
            if len(invalid_chars) == 1:
                raise InvalidHexStringError(f"Invalid hexadecimal character: {invalid_chars[0]}")
            else:
                chars_str = ", ".join(invalid_chars)
                raise InvalidHexStringError(f"Invalid hexadecimal characters: {chars_str}")
    
    @staticmethod
    def _pad_hex_string(hex_str: str) -> str:
        """
        将十六进制字符串填充到8字符
        
        Args:
            hex_str: 要填充的字符串
            
        Returns:
            填充后的8字符字符串
        """
        return hex_str.upper().zfill(Float32HexConverter.HEX_STRING_LENGTH)


# 模块级别的便捷函数
def float32_to_hex(value: float) -> str:
    """
    将float32值转换为8字符十六进制字符串
    
    Args:
        value: 要转换的float32值
        
    Returns:
        8字符大写十六进制字符串
    """
    return Float32HexConverter.float32_to_hex(value)


def hex_to_float32(hex_str: str) -> float:
    """
    将十六进制字符串转换为float32值
    
    Args:
        hex_str: 十六进制字符串（1-8字符）
        
    Returns:
        转换后的float32值
    """
    return Float32HexConverter.hex_to_float32(hex_str)