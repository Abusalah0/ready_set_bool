/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 16:44:15 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/22 16:44:42 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "negation_normal_form.h"

int main(int argc, char const *argv[])
{
    try
    {
        if (argc == 2)
            cout << negation_normal_form(argv[1]) << '\n';
        else
        {
            int failures = 0;
            auto test = [&](string formula, string expected) {
                string r = negation_normal_form(formula);
                if (r == expected)
                    cout << "OK: " << formula << " = " << r << '\n';
                else
                {
                    cout << "FAIL: " << formula  << " expected " << expected << " got " << r << '\n';
                    ++failures;
                }   
            };
            
            test("AB=", "AB&A!B!&|");
            test("AB=!", "AB!&A!B&|");
            test("AB=!!", "AB&A!B!&|");
            test("AA=", "AA&A!A!&|");
            
            test("AB>", "A!B|");
            test("AB>!", "AB!&");
            test("AB>!!", "A!B|");
            test("AB|!", "A!B!&");
            
            test("A", "A");
            test("A!", "A!");
            test("A!!", "A");
            test("AB&", "AB&");
            test("AB&!", "A!B!|");
            test("AB|!", "A!B!&");
            test("AB&C|!", "A!B!|C!&");
            
            if (failures)
            {
                std::cerr << failures << " test(s) failed\n";
                return 1;
            }
            cout << "All tests passed!\n";
        }
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    };
    
    return 0;
}
