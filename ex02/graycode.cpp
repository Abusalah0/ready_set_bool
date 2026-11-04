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
#include <string>
#include <cstdint>

uint32_t gray_code(uint32_t n)
{
    return n ^ (n >> 1);
}

int main(int argc, char const *argv[])
{
    try {
        if (argc == 2) {
            uint32_t a = static_cast<uint32_t>(std::stoul(argv[1]));
            std::cout << gray_code(a) << '\n';
            return 0;
        }
        int failures = 0;
        auto test = [&](uint32_t a, uint32_t expected) {
            uint32_t result = gray_code(a);
            if (result == expected)
                std::cout << "OK: " << a << " = " << result << '\n';
            else {
                std::cout << "FAIL: " << a << " expected " << expected << " got " << result << '\n';
                ++failures;
            }
        };

        test(0u, 0u);
        test(1u, 1u);
        test(2u, 3u);
        test(3u, 2u);
        test(4u, 6u);
        test(5u, 7u);
        test(6u, 5u);
        test(7u, 4u);
        test(8u, 12u);
        test(4294967295u, 2147483648u);
        if (failures) return 1;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
