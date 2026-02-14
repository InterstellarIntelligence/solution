"""
Type aliases for the navigation module.
"""

from typing import TypeAlias

# Unsigned integers
u8: TypeAlias = int
u16: TypeAlias = int
u32: TypeAlias = int
u64: TypeAlias = int

# Signed integers
i8: TypeAlias = int
i16: TypeAlias = int
i32: TypeAlias = int
i64: TypeAlias = int

# Floating point
f32: TypeAlias = float
f64: TypeAlias = float

# Additional types (from C++ conventions)
byte: TypeAlias = int 
usize: TypeAlias = int     
isize: TypeAlias = int     
