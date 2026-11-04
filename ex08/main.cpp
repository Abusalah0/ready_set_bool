#include "powerset.hpp"
#include <algorithm>
#include <iostream>
#include <string>

int main(int argc, char const *argv[])
{
    try {
        std::vector<int> input;
        for (int i = 1; i < argc; ++i) input.push_back(std::stoi(argv[i]));
        if (argc > 1) {
            for (const auto& subset : powerset(input)) {
                std::cout << '{';
                for (int value : subset) std::cout << ' ' << value;
                std::cout << " }\n";
            }
            return 0;
        }
        int failures = 0;
        auto test = [&](const std::vector<int>& set, std::vector<std::vector<int>> expected) {
            auto result = powerset(set);
            std::sort(result.begin(), result.end());
            std::sort(expected.begin(), expected.end());
            if (result == expected)
                std::cout << "OK: powerset of " << set.size() << " elements\n";
            else {
                std::cout << "FAIL: powerset of " << set.size() << " elements\n";
                ++failures;
            }
        };
        test({}, {{}});
        test({1}, {{}, {1}});
        test({1, 2}, {{}, {1}, {2}, {1, 2}});
        test({-1, 0}, {{}, {-1}, {0}, {-1, 0}});
        if (failures) return 1;
        std::cout << "All powerset tests passed!\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
