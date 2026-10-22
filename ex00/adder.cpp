/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adder.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 01:42:38 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/22 16:47:00 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <cstdlib>

int sum(int a, int b)
{
    int carry = 0;
    
    while (b != 0)
    {
        carry = (a & b) << 1; // all of the carries
        a ^= b; // addition without carries
        b = carry;
    }
    return (a);
}

using std::cout;
int main(int argc, char const *argv[])
{
    if (argc == 3)// 2 numbers as args
    {
        int a = atoi(argv[1]);
        int b = atoi(argv[2]);
        cout << "Adding " << a << " + " << b << " = " << sum(a, b) << '\n';
    }
    else
    {
        int failures = 0;

        auto test = [&](int a, int b, int expected) {
            int r = sum(a, b);
            if (r == expected)
                cout << "OK: " << a << " + " << b << " = " << r << '\n';
            else
            {
                cout << "FAIL: " << a << " + " << b << " expected " << expected << " got " << r << '\n';
                ++failures;
            }
        };

        test(0, 0, 0);
        test(1, 2, 3);
        test(-1, 1, 0);
        test(100, 200, 300);
        test(-5, -7, -12);
        test(2147483646, 1, 2147483647);

        if (failures)
            cout << failures << " test(s) failed\n";

        if (failures)
            return (1);
    }
    return (0);
}
