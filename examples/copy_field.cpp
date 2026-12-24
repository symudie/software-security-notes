// C++17. Offsets and lengths are measured in bytes.
#include <cstddef>
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include <string_view>

std::optional<std::string> copy_field(std::string_view input,
                                      std::size_t offset,
                                      std::size_t length) {
    if (offset > input.size() || length > input.size() - offset) {
        return std::nullopt;
    }
    return std::string(input.substr(offset, length));
}

int main() {
    int checks = 0;
    int failures = 0;
    auto check = [&](bool ok, const char* label) {
        ++checks;
        if (!ok) {
            std::cerr << "FAIL  " << label << '\n';
            ++failures;
        }
    };

    check(copy_field("paper", 1, 3) == "ape", "middle of input");
    check(copy_field("paper", 5, 0) == "", "empty field at end");
    check(!copy_field("paper", 5, 1), "missing byte at end");
    check(!copy_field("paper", 6, 0), "offset past end");
    check(copy_field("", 0, 0) == "", "empty input");
    check(!copy_field("paper", 1, std::numeric_limits<std::size_t>::max()),
          "length greater than remaining space");

    std::optional<std::string> result;
    {
        const std::string record = "first,second";
        result = copy_field(record, 6, 6);
    }
    check(result == "second", "result owns its bytes");

    std::cout << checks - failures << '/' << checks << " checks passed\n";
    return failures == 0 ? 0 : 1;
}
