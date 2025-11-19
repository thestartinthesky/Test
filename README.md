# Modern C++ CSV Parser (C++20/C++23)

A header-only, modern C++ CSV parser leveraging C++20 and C++23 features for efficient and expressive CSV file handling.

## Features

- **Header-only**: Just include `csv_parser.hpp`
- **Modern C++ Features**:
  - C++20 Concepts for type safety
  - C++20 Ranges for filtering and transforming data
  - `std::string_view` for efficient string handling
  - `std::optional` for safe type conversions
  - `constexpr` and `[[nodiscard]]` attributes
  - Structured bindings support
- **Flexible Configuration**:
  - Custom delimiters (CSV, TSV, etc.)
  - Quote character customization
  - Header/headerless parsing
  - Whitespace trimming
  - Empty line handling
- **Type-Safe Conversions**: Get fields as integers, floats, or strings with error handling
- **Column Access**: Access by index or column name
- **Functional Programming**: Filter and transform rows using ranges

## C++20/C++23 Features Used

### Concepts (C++20)
```cpp
template<typename T>
concept StringLike = std::convertible_to<T, std::string_view>;

template<typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;
```

### Ranges (C++20)
```cpp
// Filter rows
auto adults = parser.filter([](const auto& row) {
    auto age = row.get<int>("age");
    return age && *age >= 18;
});

// Transform rows
auto names = parser.transform([](const auto& row) {
    return std::string(row["name"]);
});
```

### std::filesystem (C++17/20)
```cpp
parser.parse_file(std::filesystem::path("data.csv"));
```

### Attributes
```cpp
[[nodiscard]] bool parse_file(const std::filesystem::path& path);
[[nodiscard]] std::optional<T> get(size_t index) const;
```

## Quick Start

### Basic Usage

```cpp
#include "csv_parser.hpp"

int main() {
    csv::Parser parser;
    parser.parse_file("data.csv");

    // Access by index
    for (const auto& row : parser) {
        std::cout << row[0] << ", " << row[1] << "\n";
    }

    // Access by column name
    for (const auto& row : parser) {
        std::cout << "Name: " << row["name"]
                  << ", Age: " << row["age"] << "\n";
    }
}
```

### Type Conversion

```cpp
for (const auto& row : parser) {
    auto age = row.get<int>("age");
    auto salary = row.get<double>("salary");

    if (age && salary) {
        std::cout << "Age: " << *age
                  << ", Salary: $" << *salary << "\n";
    }
}
```

### Filtering with Ranges

```cpp
// Filter rows where age >= 18
auto adults = parser.filter([](const auto& row) {
    auto age = row.get<int>("age");
    return age && *age >= 18;
});

for (const auto& row : adults) {
    std::cout << row["name"] << "\n";
}
```

### Custom Configuration

```cpp
csv::ParserConfig config;
config.delimiter = '\t';  // Tab-separated
config.has_header = false;
config.trim_whitespace = true;

csv::Parser parser(config);
parser.parse_string(tsv_data);
```

## Building

### Using CMake

```bash
mkdir build && cd build
cmake ..
make

# Run example
./csv_example

# Run tests
./csv_test
```

### Manual Compilation

```bash
# Requires C++20 or later
g++ -std=c++20 -o example example.cpp
g++ -std=c++23 -o example example.cpp  # For C++23

# Clang
clang++ -std=c++20 -o example example.cpp

# MSVC
cl /std:c++20 /EHsc example.cpp
```

## Requirements

- **C++20 or later** (C++23 recommended)
- Compiler support:
  - GCC 10+ (C++20), GCC 11+ (better C++20/23 support)
  - Clang 13+ (C++20), Clang 16+ (C++23)
  - MSVC 2019 16.11+ (C++20), MSVC 2022 (C++23)

## API Reference

### `csv::Parser`

#### Methods

- `bool parse_file(const std::filesystem::path& path)`
  - Parse CSV from file

- `bool parse_string(std::string_view csv_content)`
  - Parse CSV from string

- `const Row& operator[](size_t index)`
  - Access row by index

- `size_t row_count() const`
  - Get number of rows

- `size_t column_count() const`
  - Get number of columns

- `const std::vector<std::string>& header() const`
  - Get header row

- `auto filter(Pred&& pred) const`
  - Filter rows using predicate

- `auto transform(Func&& func) const`
  - Transform rows using function

### `csv::Row`

#### Methods

- `std::string_view operator[](size_t index)`
  - Access field by index

- `std::string_view operator[](std::string_view column_name)`
  - Access field by column name

- `std::optional<T> get<T>(size_t index)`
  - Get field as type T with safe conversion

- `std::optional<T> get<T>(std::string_view column_name)`
  - Get field by name as type T

- `size_t size() const`
  - Get number of fields

### `csv::ParserConfig`

```cpp
struct ParserConfig {
    char delimiter = ',';           // Field delimiter
    char quote = '"';               // Quote character
    bool skip_empty_lines = true;   // Skip empty lines
    bool trim_whitespace = true;    // Trim whitespace from fields
    bool has_header = true;         // First row is header
};
```

## Examples

See `example.cpp` for comprehensive examples including:
- Basic parsing
- Column name access
- Type conversion
- Filtering with ranges
- Transforming data
- Custom delimiters
- Parsing from strings

## Running Tests

```bash
./csv_test
```

The test suite covers:
- Basic parsing
- Quoted fields with escaped quotes
- Type conversions
- Range-based filtering
- Custom delimiters
- Empty line handling
- Headerless CSV files

## License

This project is provided as-is for educational and commercial use.

## Contributing

Feel free to submit issues and enhancement requests!
