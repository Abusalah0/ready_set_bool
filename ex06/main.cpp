#include "conjunctive_normal_form.h"

int main(int argc, char const *argv[])
{
    try {
        if (argc == 2) {
            std::cout << conjunctive_normal_form(argv[1]) << '\n';
            return 0;
        }
        int failures = 0;
        auto test = [&](string formula, string expected) {
            string result = conjunctive_normal_form(formula);
            if (result == expected)
                std::cout << "OK: " << formula << " = " << result << '\n';
            else {
                std::cout << "FAIL: " << formula << " expected " << expected << " got " << result << '\n';
                ++failures;
            }
        };
        test("A", "A");
        test("AB&!", "A!B!|");
        test("AB|!", "A!B!&");
        test("AB>", "A!B|");
        test("AB|C&", "AB|C&");
        test("ABCD&|&", "ABC|BD|&&");
        test("AB&C&D&", "ABCD&&&");
        return failures ? 1 : 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
