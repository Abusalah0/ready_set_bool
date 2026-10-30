/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sat.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 22:20:34 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/30 22:31:24 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sat.h"

bool    sat(const string& formula)
{
    string  chars = get_vars(formula);
    int var_count = chars.size();
    int table_length = 1 << var_count;
        
    vector<vector<int>> truth_table(table_length, vector<int>(var_count + 1, 0));
    
    generate_truth_table(truth_table, var_count);

    unique_ptr<Node> tree = parse_formula(formula);
    std::array<bool, 26> values{};
    
    for (int i = 0; i < table_length; i++)
    {
        for (int j = 0; j < var_count; j++)
            values[chars[j] - 'A'] = truth_table[i][j];

        truth_table[i][var_count] = evaluate(*tree, values);
        if (truth_table[i][var_count] == true)
        {
            return true;
        }
    }
    return false;
} 
