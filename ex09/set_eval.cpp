/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_eval.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 03:16:20 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/31 22:37:52 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <array>
#include <set>
#include <vector>
#include <stdexcept>
#include "set_eval.h"
#include <assert.h>

using std::vector;
using std::string;

vector<int> eval_set(const string& formula, const vector<vector<int>>& sets)
{
    string vars = get_vars(formula);

    if (vars.size() != sets.size())
        throw std::invalid_argument("Set count mismatch");

    for (size_t i = 0; i < vars.size(); ++i)
        if (vars[i] != static_cast<char>('A' + i))
            throw std::invalid_argument("Expected variables A, B, ...");

    auto tree = parse_formula(formula);

    std::set<int> universe;
    vector<std::set<int>> input_sets;
    
    for (const auto& s : sets)
    {
        input_sets.emplace_back(s.begin(), s.end());
        universe.insert(s.begin(), s.end());
    }

    vector<int> result;
    std::array<bool, 26> values{};

    for (int element : universe)
    {
        values.fill(false);

        for (size_t i = 0; i < vars.size(); ++i)
        {
            values[vars[i] - 'A'] =
                input_sets[i].count(element) != 0;
        }

        if (evaluate(*tree, values))
            result.push_back(element);
    }

    return result;
}
