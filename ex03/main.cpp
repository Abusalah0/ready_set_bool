/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 16:46:05 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/22 16:46:15 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "boolean_eval.h"

int main(int argc, char const *argv[])
{
    if (argc == 2)
    {
        cout << argv[1] <<" evaluates to :" << eval_formula(argv[1]) << std::endl;  
        return 0;
    }
    int failures = 0;

    auto test = [&](string formula, bool expected) {
        bool r = eval_formula(formula);
        if (r == expected)
            cout << "OK: " << formula << " = " << r << '\n';
        else
        {
            cout << "FAIL: " << formula  << " expected " << expected << " got " << r << '\n';
            ++failures;
        }
    };

    test("10&", 0);
    test("10|", 1);
    test("11>", 1);
    test("10=", 0);
    test("1011||=", 1);
    
    // NOT
    test("1!", false);
    test("0!", true);
    test("1!!", true);

    // XOR
    test("10^", true);
    test("11^", false);
    test("00^", false);

    // Implication
    test("10>", false);
    test("01>", true);
    test("00>", true);

    // Equivalence
    test("11=", true);
    test("00=", true);

    // Nested expressions
    test("10&!", true);
    test("10|!", false);
    test("101|&", true);
    test("10&1|", true);

    if (failures)
        cout << failures << " test(s) failed\n";

    if (failures)
        return (1);
    return 0;
}
