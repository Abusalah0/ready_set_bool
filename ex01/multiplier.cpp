/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   multiplier.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 17:46:07 by abdsalah          #+#    #+#             */
/*   Updated: 2026/05/26 18:21:34 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

int multiplier(int a, int b)
{
    int result = 0;
    unsigned int ua = a;
    unsigned int ub = b;
    
    while (ub != 0)
    {
        if (ub & 1)
            result += ua;

        ua <<= 1;
        ub >>= 1;
    }
    
    return (result);
}

#include <iostream>
#include <cstdlib>

using std::cout;
int main(int argc, char const *argv[])
{
    if (argc == 3)// 2 numbers as args
    {
        int a = atoi(argv[1]);
        int b = atoi(argv[2]);
        cout << "Multiply " << a << " * " << b << " = " << multiplier(a, b) << '\n';
    }
    else
    {
        int failures = 0;

        auto test = [&](int a, int b, int expected) {
            int r = multiplier(a, b);
            if (r == expected)
                cout << "OK: " << a << " * " << b << " = " << r << '\n';
            else
            {
                cout << "FAIL: " << a << " * " << b << " expected " << expected << " got " << r << '\n';
                ++failures;
            }
        };

        test(0, 0, 0);
        test(1, 2, 2);
        test(-1, 1, -1);
        test(100, 200, 20000);
        test(-5, -7, 35);
        test(2147483646, 1, 2147483646);

        if (failures)
            cout << failures << " test(s) failed\n";

        if (failures)
            return (1);
    }
    return (0);
}
