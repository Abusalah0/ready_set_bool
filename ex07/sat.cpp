/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sat.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 22:20:34 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/31 02:56:43 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sat.h"

bool sat(const string& formula)
{
    string chars = get_vars(formula);
    size_t var_count = chars.size();
    size_t combinations = size_t{1} << var_count;

    auto tree = parse_formula(formula);
    std::array<bool, 26> values{};

    for (size_t i = 0; i < combinations; i++)
    {
        for (size_t j = 0; j < var_count; j++)
        {
            values[chars[j] - 'A'] = (i >> (var_count - j - 1)) & 1;
        }

        if (evaluate(*tree, values))
            return true;
    }

    return false;
}
