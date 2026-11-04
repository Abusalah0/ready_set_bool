/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   powerset.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 02:31:20 by abdsalah          #+#    #+#             */
/*   Updated: 2026/11/04 14:11:00 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "powerset.hpp"
#include <utility>
#include <vector>

using std::vector;

vector<vector<int>> powerset(const vector<int>& set)
{
    vector<vector<int>> result(1);

    for (int element : set)
    {
        size_t current_size = result.size();

        for (size_t i = 0; i < current_size; i++)
        {
            vector<int> subset = result[i];
            subset.push_back(element);
            result.push_back(std::move(subset));
        }
    }

    return result;
}
