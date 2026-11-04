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
#include <string>
#include <cstdint>

uint32_t adder(uint32_t a, uint32_t b)
{
    while (b != 0)
    {
        uint32_t carry = (a & b) << 1;
        a = a ^ b;
        b = carry;
    }
    return a;
}

int main(int argc, char const *argv[])
{
    try {
        if (argc == 3) {
            uint32_t a = static_cast<uint32_t>(std::stoul(argv[1]));
            std::cout << adder(a, static_cast<uint32_t>(std::stoul(argv[2]))) << '\n';
            return 0;
        }
        int failures = 0;
        auto test = [&](uint32_t a, uint32_t b, uint32_t expected) {
            uint32_t result = adder(a, b);
            if (result == expected)
                std::cout << "OK: " << a << " = " << result << '\n';
            else {
                std::cout << "FAIL: " << a << " expected " << expected << " got " << result << '\n';
                ++failures;
            }
        };

        test(0u, 0u, 0u);
        test(1u, 2u, 3u);
        test(100u, 200u, 300u);
        test(4294967295u, 0u, 4294967295u);
        test(4294967295u, 1u, 0u);
        if (failures) return 1;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
