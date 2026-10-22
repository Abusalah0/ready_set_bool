/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graycode.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 18:22:26 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/22 16:46:46 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <cstdlib>

using std::cout;

int gray_code(int n)
{
    return n ^ (n >> 1);
}

int main(int argc, char const *argv[])
{
    if (argc == 2)// 2 numbers as args
    {
        int a = atoi(argv[1]);
        cout << "graycode of " << a << " = " << gray_code(a) << '\n';
    }
    else
    {
        int failures = 0;

        auto test = [&](int a, int expected) {
            int r = gray_code(a);
            if (r == expected)
                cout << "OK: " << a << " = " << r << '\n';
            else
            {
                cout << "FAIL: " << a  << " expected " << expected << " got " << r << '\n';
                ++failures;
            }
        };

        test(0,0);
        test(1,1);
        test(2, 3);
        test(3, 2);
        test(4, 6);
        test(6, 5);
        test(7, 4);
        test(8, 12);

        if (failures)
            cout << failures << " test(s) failed\n";

        if (failures)
            return (1);
    }
    return (0);
}
