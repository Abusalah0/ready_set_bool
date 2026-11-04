/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   multiplier.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/26 17:46:07 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/22 16:47:17 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>
#include <cstdint>

static uint32_t adder(uint32_t a, uint32_t b)
{
    while (b != 0)
    {
        uint32_t carry = (a & b) << 1;
        a = a ^ b;
        b = carry;
    }
    return a;
}

uint32_t multiplier(uint32_t a, uint32_t b)
{
    uint32_t result = 0;
    for (unsigned int i = 0; i < 32; ++i)
    {
        if (b & 1)
            result = adder(result, a);
        a = a << 1;
        b = b >> 1;
    }
    return result;
}

int main(int argc, char const *argv[])
{
    try {
        if (argc == 3) {
            uint32_t a = static_cast<uint32_t>(std::stoul(argv[1]));
            std::cout << multiplier(a, static_cast<uint32_t>(std::stoul(argv[2]))) << '\n';
            return 0;
        }
        int failures = 0;
        auto test = [&](uint32_t a, uint32_t b, uint32_t expected) {
            uint32_t result = multiplier(a, b);
            if (result == expected)
                std::cout << "OK: " << a << " = " << result << '\n';
            else {
                std::cout << "FAIL: " << a << " expected " << expected << " got " << result << '\n';
                ++failures;
            }
        };

        test(0u, 42u, 0u);
        test(1u, 2u, 2u);
        test(100u, 200u, 20000u);
        test(4294967295u, 1u, 4294967295u);
        test(4294967295u, 2u, 4294967294u);
        if (failures) return 1;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
