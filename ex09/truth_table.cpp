/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   truth_table.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 03:12:53 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/31 03:17:28 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "set_eval.h"

using std::string;

string get_vars(const string& formula)
{
    std::set<char> vars;
    
    for (char c : formula)
    {
        if (c >= 'A' && c <= 'Z')
            vars.insert(c);
    }
    
    if (vars.empty())
    {
        throw std::runtime_error("no variables in formula");
    }

    return string(vars.begin(), vars.end());
}

void generate_truth_table(vector<vector<int>>& truth_table, int var_count)
{
    int size = truth_table.size();
    
    for (int i = 0; i < size; i++)
        for (int j = 0; j < var_count; j++)
            truth_table[i][j] = (i >> (var_count - j - 1)) & 1; 
}
