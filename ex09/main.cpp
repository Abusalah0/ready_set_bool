#include "set_eval.h"

int main()
{
    int failures = 0;
    auto test = [&](string formula, vector<vector<int>> sets, vector<int> expected) {
        auto result = eval_set(formula, sets);
        if (result == expected)
            std::cout << "OK: " << formula << '\n';
        else {
            std::cout << "FAIL: " << formula << '\n';
            ++failures;
        }
    };

    test("AB&", {{0,1,2}, {0,3,4}}, {0});
    test("AB|", {{0,1,2}, {3,4,5}}, {0,1,2,3,4,5});
    test("A!", {{0,1,2}}, {});
    test("AB^", {{1,2}, {2,3}}, {1,3});
    test("AB>", {{1,2}, {2,3}}, {2,3});
    test("AB=", {{1,2}, {2,3}}, {2});
    test("AB!&", {{-1,0,2}, {2,3}}, {-1,0});
    test("AB|", {{}, {1,2}}, {1,2});
    return failures ? 1 : 0;
}
