/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_map.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 14:15:13 by abdsalah          #+#    #+#             */
/*   Updated: 2026/11/04 14:16:38 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "reverse_map.hpp"

std::pair<uint16_t, uint16_t> reverse_map(double n)
{
    uint32_t code = static_cast<uint32_t>(
        n * 4294967295.0 + 0.5
    );

    uint16_t x = code >> 16;
    uint16_t y = code & 0xFFFF;

    return {x, y};
}