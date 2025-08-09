# Generic String Template Library

A C++ template-based string library that provides a generic, type-safe alternative to `std::string` with support for any character type and advanced transformation capabilities.

## Features

- **Generic Template Design**: Works with any character type (`char`, `wchar_t`, `char16_t`, `char32_t`, etc.)
- **Dynamic and Static Polymorphism**: Supports both runtime and compile-time transformations
- **Rich Operator Overloading**: Natural string operations with `+`, `*`, comparison operators
- **Safe Memory Management**: Built on `std::vector` with automatic memory handling
- **Exception Safety**: Proper error handling with meaningful exception messages
- **Move Semantics**: Efficient C++11 move constructors and assignment operators

## Project Structure

```
.
├── string.h        # Main header file with class declaration
├── string.tpp      # Template implementation (referenced from paste.txt)
├── main.cpp        # Interactive demo program
└── README.md       # This file
```

## Quick Start

### Basic Usage

```cpp
#include "string.h"

// Create strings
String<char> s1("Hello");
String<char> s2(" World!");

// Concatenation
String<char> result = s1 + s2;  // "Hello World!"

// Repetition
String<char> repeated = s1 * 3;  // "HelloHelloHello"

// Substring
String<char> sub = s1.substr(1, 3);  // "ell"
```

### Transformations

#### Dynamic Polymorphism (Runtime)
```cpp
class ToUpper : public Transformer<char> {
public:
    char operator()(const char& ch) const override {
        return std::toupper(ch);
    }
};

String<char> text("hello");
ToUpper transformer;
text.apply(transformer);  // "HELLO"
```

#### Static Polymorphism (Compile-time)
```cpp
struct ToLower {
    char operator()(const char& ch) const {
        return std::tolower(ch);
    }
};

String<char> text("HELLO");
ToLower transformer;
text.modify(transformer);  // "hello"
```

## API Reference

### Constructors

```cpp
String();                           // Default constructor
String(const String& other);        // Copy constructor
String(String&& other) noexcept;    // Move constructor
String(size_t count, const T& ch);  // Fill constructor
String(const T* cstr);              // C-string constructor
String(const T* begin, const T* end); // Range constructor
```

### Core Methods

| Method | Description |
|--------|-------------|
| `length()` | Returns the number of characters |
| `empty()` | Checks if the string is empty |
| `clear()` | Removes all characters |
| `operator[]` | Access character at index (with bounds checking) |
| `substr(pos, len)` | Extract substring |

### Operators

| Operator | Description |
|----------|-------------|
| `+` | String concatenation |
| `*` | String repetition |
| `==`, `!=`, `<`, `>`, `<=`, `>=` | Comparison operators |
| `<<`, `>>` | Stream input/output (for `char` specialization) |

### Transformations

| Method | Type | Description |
|--------|------|-------------|
| `apply(transformer)` | Dynamic | Apply transformation using virtual function |
| `modify(transformer)` | Static | Apply transformation using template function |
| `transformed(transformer)` | Static | Create new transformed string |

## Building and Running

### Prerequisites
- C++11 compatible compiler (GCC 4.8+, Clang 3.3+, MSVC 2013+)
- Standard Template Library

### Compilation

```bash
# Using GCC
g++ -std=c++11 -Wall -Wextra -O2 main.cpp -o string_demo

# Using Clang
clang++ -std=c++11 -Wall -Wextra -O2 main.cpp -o string_demo

# Using MSVC
cl /EHsc /std:c++11 main.cpp
```

### Running the Demo

```bash
./string_demo
```

The demo provides an interactive menu to test all library features:

```
=== STRING MENU ===
1. Enter string s1
2. Enter string s2
3. Show strings
4. Concatenate s1 + s2
5. Repeat s1 * n
6. Substring from s1
7. Transform s1 to UPPERCASE
8. Transform s1 to lowercase (static)
0. Exit
```

## Advanced Usage

### Working with Different Character Types

```cpp
// Unicode support
String<wchar_t> wide_string(L"Hello, 世界!");
String<char32_t> utf32_string(U"Emoji: 🚀🌟");

// Cross-type conversion
String<char> ascii("Hello");
String<wchar_t> wide(ascii);  // Automatic conversion
```

### Custom Transformations

```cpp
// ROT13 cipher
struct Rot13 {
    char operator()(char ch) const {
        if (ch >= 'a' && ch <= 'z') {
            return 'a' + (ch - 'a' + 13) % 26;
        }
        if (ch >= 'A' && ch <= 'Z') {
            return 'A' + (ch - 'A' + 13) % 26;
        }
        return ch;
    }
};

String<char> secret("Hello");
secret.modify(Rot13{});  // "Uryyb"
```

## Error Handling

The library uses exceptions for error conditions:

- `std::invalid_argument`: For invalid constructor arguments or negative repeat counts
- `std::out_of_range`: For invalid indices or substring positions

```cpp
try {
    String<char> s("test");
    char ch = s[10];  // Throws std::out_of_range
} catch (const std::exception& e) {
    std::cout << "Error: " << e.what() << std::endl;
}
```

## Performance Considerations

- **Move Semantics**: Efficient for temporary objects and return values
- **Memory Management**: Uses `std::vector` for optimal memory allocation
- **Template Specialization**: Compile-time optimization for specific character types
- **Reserve Strategy**: Consider using `reserve()` for known-size operations
