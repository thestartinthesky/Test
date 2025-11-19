#pragma once

#include <algorithm>
#include <concepts>
#include <fstream>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>
#include <optional>
#include <stdexcept>
#include <filesystem>
#include <unordered_map>

namespace csv {

// Concepts for type safety (C++20)
template<typename T>
concept StringLike = std::convertible_to<T, std::string_view>;

template<typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

// CSV Parser Configuration
struct ParserConfig {
    char delimiter = ',';
    char quote = '"';
    bool skip_empty_lines = true;
    bool trim_whitespace = true;
    bool has_header = true;
};

// CSV Row class with modern features
class Row {
public:
    Row() = default;
    explicit Row(std::vector<std::string> fields) : fields_(std::move(fields)) {}

    // Get field by index
    [[nodiscard]] std::string_view operator[](size_t index) const {
        if (index >= fields_.size()) {
            throw std::out_of_range("Field index out of range");
        }
        return fields_[index];
    }

    // Get field by column name (requires header)
    [[nodiscard]] std::string_view operator[](std::string_view column_name) const {
        if (!column_map_) {
            throw std::runtime_error("No header available for column lookup");
        }
        auto it = column_map_->find(std::string(column_name));
        if (it == column_map_->end()) {
            throw std::out_of_range("Column not found: " + std::string(column_name));
        }
        return fields_[it->second];
    }

    // Get field as specific type with error handling
    template<Numeric T>
    [[nodiscard]] std::optional<T> get(size_t index) const {
        if (index >= fields_.size()) {
            return std::nullopt;
        }
        try {
            if constexpr (std::is_integral_v<T>) {
                if constexpr (std::is_same_v<T, long long>) {
                    return std::stoll(fields_[index]);
                } else {
                    return static_cast<T>(std::stoi(fields_[index]));
                }
            } else {
                return static_cast<T>(std::stod(fields_[index]));
            }
        } catch (...) {
            return std::nullopt;
        }
    }

    template<Numeric T>
    [[nodiscard]] std::optional<T> get(std::string_view column_name) const {
        if (!column_map_) {
            return std::nullopt;
        }
        auto it = column_map_->find(std::string(column_name));
        if (it == column_map_->end()) {
            return std::nullopt;
        }
        return get<T>(it->second);
    }

    [[nodiscard]] size_t size() const noexcept { return fields_.size(); }
    [[nodiscard]] bool empty() const noexcept { return fields_.empty(); }

    // Range support (C++20)
    [[nodiscard]] auto begin() const { return fields_.begin(); }
    [[nodiscard]] auto end() const { return fields_.end(); }

    // Structured binding support
    template<size_t N>
    [[nodiscard]] decltype(auto) get() const {
        static_assert(N < 100, "Field index too large");
        return fields_[N];
    }

    void set_column_map(const std::unordered_map<std::string, size_t>* map) {
        column_map_ = map;
    }

private:
    std::vector<std::string> fields_;
    const std::unordered_map<std::string, size_t>* column_map_ = nullptr;
};

// CSV Parser class
class Parser {
public:
    explicit Parser(ParserConfig config = {}) : config_(std::move(config)) {}

    // Parse from file
    [[nodiscard]] bool parse_file(const std::filesystem::path& path) {
        std::ifstream file(path);
        if (!file.is_open()) {
            return false;
        }

        rows_.clear();
        header_.clear();
        column_map_.clear();

        std::string line;
        bool first_line = true;

        while (std::getline(file, line)) {
            if (config_.skip_empty_lines && line.empty()) {
                continue;
            }

            auto fields = parse_line(line);

            if (first_line && config_.has_header) {
                header_ = std::move(fields);
                build_column_map();
                first_line = false;
            } else {
                rows_.emplace_back(std::move(fields));
                rows_.back().set_column_map(&column_map_);
            }
        }

        return true;
    }

    // Parse from string
    [[nodiscard]] bool parse_string(std::string_view csv_content) {
        rows_.clear();
        header_.clear();
        column_map_.clear();

        auto lines = csv_content
            | std::views::split('\n')
            | std::views::transform([](auto&& rng) {
                return std::string_view(&*rng.begin(), std::ranges::distance(rng));
            });

        bool first_line = true;
        for (auto line : lines) {
            if (config_.skip_empty_lines && line.empty()) {
                continue;
            }

            auto fields = parse_line(line);

            if (first_line && config_.has_header) {
                header_ = std::move(fields);
                build_column_map();
                first_line = false;
            } else {
                rows_.emplace_back(std::move(fields));
                rows_.back().set_column_map(&column_map_);
            }
        }

        return true;
    }

    // Access rows
    [[nodiscard]] const Row& operator[](size_t index) const {
        if (index >= rows_.size()) {
            throw std::out_of_range("Row index out of range");
        }
        return rows_[index];
    }

    [[nodiscard]] size_t row_count() const noexcept { return rows_.size(); }
    [[nodiscard]] size_t column_count() const noexcept {
        return config_.has_header ? header_.size() :
               (rows_.empty() ? 0 : rows_[0].size());
    }

    [[nodiscard]] const std::vector<std::string>& header() const noexcept {
        return header_;
    }

    // Range support
    [[nodiscard]] auto begin() const { return rows_.begin(); }
    [[nodiscard]] auto end() const { return rows_.end(); }

    // Filter rows using ranges (C++20)
    template<typename Pred>
    [[nodiscard]] auto filter(Pred&& pred) const {
        return rows_ | std::views::filter(std::forward<Pred>(pred));
    }

    // Transform rows using ranges (C++20)
    template<typename Func>
    [[nodiscard]] auto transform(Func&& func) const {
        return rows_ | std::views::transform(std::forward<Func>(func));
    }

private:
    [[nodiscard]] std::vector<std::string> parse_line(std::string_view line) const {
        std::vector<std::string> fields;
        std::string current_field;
        bool in_quotes = false;

        for (size_t i = 0; i < line.size(); ++i) {
            char c = line[i];

            if (c == config_.quote) {
                if (in_quotes && i + 1 < line.size() && line[i + 1] == config_.quote) {
                    // Escaped quote
                    current_field += config_.quote;
                    ++i;
                } else {
                    in_quotes = !in_quotes;
                }
            } else if (c == config_.delimiter && !in_quotes) {
                fields.push_back(trim_field(current_field));
                current_field.clear();
            } else {
                current_field += c;
            }
        }

        // Add last field
        fields.push_back(trim_field(current_field));

        return fields;
    }

    [[nodiscard]] std::string trim_field(std::string_view field) const {
        if (!config_.trim_whitespace) {
            return std::string(field);
        }

        auto start = std::ranges::find_if_not(field, ::isspace);
        auto end = std::ranges::find_if_not(field | std::views::reverse, ::isspace).base();

        if (start >= end) {
            return "";
        }

        return std::string(start, end);
    }

    void build_column_map() {
        for (size_t i = 0; i < header_.size(); ++i) {
            column_map_[header_[i]] = i;
        }
    }

    ParserConfig config_;
    std::vector<Row> rows_;
    std::vector<std::string> header_;
    std::unordered_map<std::string, size_t> column_map_;
};

} // namespace csv

// Support for structured bindings (C++17/20)
namespace std {
    template<>
    struct tuple_size<csv::Row> : std::integral_constant<size_t, 100> {};

    template<size_t N>
    struct tuple_element<N, csv::Row> {
        using type = std::string;
    };
}
