#include "csv_parser.hpp"
#include <iostream>
#include <cassert>

void test_basic_parsing() {
    std::cout << "Testing basic parsing...\n";

    std::string csv_data = R"(name,age,city
John,30,NYC
Jane,25,LA)";

    csv::Parser parser;
    assert(parser.parse_string(csv_data));
    assert(parser.row_count() == 2);
    assert(parser.column_count() == 3);

    std::cout << "✓ Basic parsing test passed\n";
}

void test_quoted_fields() {
    std::cout << "Testing quoted fields...\n";

    std::string csv_data = R"(name,description
"Product A","This is a ""quoted"" description"
"Product B","Simple description")";

    csv::Parser parser;
    assert(parser.parse_string(csv_data));
    assert(parser.row_count() == 2);

    const auto& row = parser[0];
    assert(row["name"] == "Product A");
    assert(row["description"] == "This is a \"quoted\" description");

    std::cout << "✓ Quoted fields test passed\n";
}

void test_type_conversion() {
    std::cout << "Testing type conversion...\n";

    std::string csv_data = R"(name,age,score
John,30,95.5
Jane,25,87.3)";

    csv::Parser parser;
    assert(parser.parse_string(csv_data));

    const auto& row = parser[0];
    auto age = row.get<int>("age");
    auto score = row.get<double>("score");

    assert(age.has_value());
    assert(*age == 30);
    assert(score.has_value());
    assert(*score > 95.0 && *score < 96.0);

    std::cout << "✓ Type conversion test passed\n";
}

void test_filtering() {
    std::cout << "Testing filtering with ranges...\n";

    std::string csv_data = R"(name,age
John,30
Jane,25
Bob,35
Alice,20)";

    csv::Parser parser;
    assert(parser.parse_string(csv_data));

    auto adults = parser.filter([](const auto& row) {
        auto age = row.template get<int>("age");
        return age && *age >= 25;
    });

    size_t count = 0;
    for (const auto& row : adults) {
        ++count;
        auto age = row.get<int>("age");
        assert(age && *age >= 25);
    }
    assert(count == 3);

    std::cout << "✓ Filtering test passed\n";
}

void test_custom_delimiter() {
    std::cout << "Testing custom delimiter...\n";

    std::string tsv_data = "name\tage\nJohn\t30\nJane\t25";

    csv::ParserConfig config;
    config.delimiter = '\t';

    csv::Parser parser(config);
    assert(parser.parse_string(tsv_data));
    assert(parser.row_count() == 2);

    const auto& row = parser[0];
    assert(row["name"] == "John");
    assert(row.get<int>("age") == 30);

    std::cout << "✓ Custom delimiter test passed\n";
}

void test_empty_lines() {
    std::cout << "Testing empty lines handling...\n";

    std::string csv_data = R"(name,age
John,30

Jane,25

)";

    csv::Parser parser;
    assert(parser.parse_string(csv_data));
    assert(parser.row_count() == 2); // Should skip empty lines

    std::cout << "✓ Empty lines test passed\n";
}

void test_no_header() {
    std::cout << "Testing CSV without header...\n";

    std::string csv_data = R"(John,30,NYC
Jane,25,LA)";

    csv::ParserConfig config;
    config.has_header = false;

    csv::Parser parser(config);
    assert(parser.parse_string(csv_data));
    assert(parser.row_count() == 2);

    const auto& row = parser[0];
    assert(row[0] == "John");
    assert(row[1] == "30");
    assert(row[2] == "NYC");

    std::cout << "✓ No header test passed\n";
}

int main() {
    std::cout << "Running CSV Parser Tests\n";
    std::cout << "========================\n\n";

    try {
        test_basic_parsing();
        test_quoted_fields();
        test_type_conversion();
        test_filtering();
        test_custom_delimiter();
        test_empty_lines();
        test_no_header();

        std::cout << "\n✓ All tests passed!\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n✗ Test failed: " << e.what() << "\n";
        return 1;
    }
}
