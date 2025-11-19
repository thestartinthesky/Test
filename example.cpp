#include "csv_parser.hpp"
#include <iostream>
#include <format>

int main() {
    // Example 1: Parse from file
    std::cout << "=== Example 1: Basic CSV Parsing ===\n\n";

    csv::Parser parser;
    if (!parser.parse_file("sample.csv")) {
        std::cerr << "Failed to open file\n";
        return 1;
    }

    // Display header
    std::cout << "Header: ";
    for (const auto& col : parser.header()) {
        std::cout << col << " | ";
    }
    std::cout << "\n\n";

    // Display all rows
    std::cout << "All rows:\n";
    for (size_t i = 0; i < parser.row_count(); ++i) {
        const auto& row = parser[i];
        std::cout << "Row " << i << ": ";
        for (const auto& field : row) {
            std::cout << field << " | ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";

    // Example 2: Access by column name
    std::cout << "=== Example 2: Access by Column Name ===\n\n";

    for (const auto& row : parser) {
        try {
            std::cout << "Name: " << row["name"]
                      << ", Age: " << row["age"]
                      << ", City: " << row["city"] << "\n";
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
        }
    }
    std::cout << "\n";

    // Example 3: Type conversion
    std::cout << "=== Example 3: Type Conversion ===\n\n";

    for (const auto& row : parser) {
        auto age = row.get<int>("age");
        if (age) {
            std::cout << "Name: " << row["name"]
                      << ", Age (as int): " << *age << "\n";
        }
    }
    std::cout << "\n";

    // Example 4: Using C++20 ranges for filtering
    std::cout << "=== Example 4: Filter with Ranges ===\n\n";

    auto adults = parser.filter([](const auto& row) {
        auto age = row.template get<int>("age");
        return age && *age >= 18;
    });

    std::cout << "Adults (age >= 18):\n";
    for (const auto& row : adults) {
        std::cout << "Name: " << row["name"]
                  << ", Age: " << row["age"] << "\n";
    }
    std::cout << "\n";

    // Example 5: Transform with ranges
    std::cout << "=== Example 5: Transform with Ranges ===\n\n";

    auto names = parser.transform([](const auto& row) {
        return std::string(row["name"]);
    });

    std::cout << "All names: ";
    for (const auto& name : names) {
        std::cout << name << " ";
    }
    std::cout << "\n\n";

    // Example 6: Parse from string
    std::cout << "=== Example 6: Parse from String ===\n\n";

    std::string csv_data = R"(product,price,quantity
Laptop,999.99,5
Mouse,29.99,50
Keyboard,79.99,30)";

    csv::Parser string_parser;
    if (!string_parser.parse_string(csv_data)) {
        std::cerr << "Failed to parse CSV data\n";
        return 1;
    }

    std::cout << "Products:\n";
    for (const auto& row : string_parser) {
        auto price = row.get<double>("price");
        auto quantity = row.get<int>("quantity");

        if (price && quantity) {
            double total = *price * *quantity;
            std::cout << "Product: " << row["product"]
                      << ", Price: $" << *price
                      << ", Quantity: " << *quantity
                      << ", Total Value: $" << total << "\n";
        }
    }
    std::cout << "\n";

    // Example 7: Custom delimiter (TSV - Tab Separated Values)
    std::cout << "=== Example 7: Custom Delimiter (TSV) ===\n\n";

    std::string tsv_data = "name\tage\tcountry\nAlice\t30\tUSA\nBob\t25\tUK";

    csv::ParserConfig tsv_config;
    tsv_config.delimiter = '\t';

    csv::Parser tsv_parser(tsv_config);
    if (!tsv_parser.parse_string(tsv_data)) {
        std::cerr << "Failed to parse TSV data\n";
        return 1;
    }

    for (const auto& row : tsv_parser) {
        std::cout << "Name: " << row["name"]
                  << ", Age: " << row["age"]
                  << ", Country: " << row["country"] << "\n";
    }

    return 0;
}
