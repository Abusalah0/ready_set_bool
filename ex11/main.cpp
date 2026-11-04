#include "reverse_map.hpp"
#include "../ex10/curve.hpp"
#include <string>

int main(int argc, char const *argv[])
{
    try {
        if (argc == 2) {
            double n = std::stod(argv[1]);
            if (!(n >= 0 && n <= 1)) return 1;
            auto point = reverse_map(n);
            std::cout << point.first << ' ' << point.second << '\n';
            return 0;
        }
        int failures = 0;
        auto test = [&](uint16_t x, uint16_t y) {
            auto result = reverse_map(map(x, y));
            if (result.first == x && result.second == y)
                std::cout << "OK: (" << x << ", " << y << ")\n";
            else {
                std::cout << "FAIL: (" << x << ", " << y << ")\n";
                ++failures;
            }
        };
        test(0, 0);
        test(1, 0);
        test(0, 1);
        test(3, 2);
        test(32768, 32768);
        test(65535, 65535);
        if (failures) return 1;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
