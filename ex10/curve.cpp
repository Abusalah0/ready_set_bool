/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   curve.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 14:08:36 by abdsalah          #+#    #+#             */
/*   Updated: 2026/11/04 14:15:24 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "curve.hpp"

double map(uint16_t x, uint16_t y)
{
    uint32_t code = (uint32_t(x) << 16) | y;

    return static_cast<double>(code) / 4294967295.0;
}