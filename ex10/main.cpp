#include "curve.hpp"
#include <string>

int main(int argc, char const *argv[])
{
    try {
        if (argc == 3) {
            auto x = std::stoul(argv[1]), y = std::stoul(argv[2]);
            if (x > 65535 || y > 65535) return 1;
            std::cout << std::setprecision(17) << map(x, y) << '\n';
            return 0;
        }
        int failures = 0;
        auto test = [&](uint16_t x, uint16_t y, double expected) {
            double result = map(x, y);
            if (result == expected)
                std::cout << "OK: (" << x << ", " << y << ")\n";
            else {
                std::cout << "FAIL: (" << x << ", " << y << ")\n";
                ++failures;
            }
        };
        test(0, 0, 0.0);
        test(0, 1, 1.0 / 4294967295.0);
        test(1, 0, 65536.0 / 4294967295.0);
        test(65535, 65535, 1.0);
        if (failures) return 1;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
