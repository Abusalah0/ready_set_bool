/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   truth_table.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 03:12:53 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/16 22:45:24 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "truth_table.h"

using std::string;

static int count_var(const string& formula, bool vars[])
{
    for (size_t i = 0; i < formula.size(); i++)
        if (formula[i] >= 'A' && formula[i] <= 'Z')
            vars[formula[i] - 'A'] = true;
    
    int count = 0;
    for (size_t i = 0; i < 26; i++)
        if (vars[i])
            count++;
    
    if (count == 0)
        throw std::runtime_error("no variables in formula");
    return count;
}

void generate_truth_table(vector<vector<int>>& truth_table, int table_len, int var_count)
{
    for (int i = 0; i < table_len; i++)
        for (int j = 0; j < var_count; j++)
            truth_table[i][j] = (i >> (var_count - j - 1)) & 1; 
}

string replace_with_value(const string& formula, const string& chars, vector<int>& truth_table)
{
    string replaced;
    
    for (size_t i = 0; i < formula.size(); i++)
    {
        if (formula[i] >= 'A' && formula[i] <= 'Z')
        {
            int pos = -1;
            for (size_t j = 0; j < chars.size(); j++)
            {
                if (chars[j] == formula[i])
                {
                    pos = j;
                    break;
                }
            }
            replaced += char (truth_table[pos] + 48);
        }
        else
            replaced += formula[i];
    }
         
    return replaced;
}

void    print_truth_table(const string& formula)
{
    int table_length;     
    int var_count;
    bool vars[26] = {};
    
    var_count = count_var(formula, vars);
    
    table_length = 1;
    for (int i = 0; i < var_count; i++)
        table_length *= 2;
        
    vector<vector<int>> truth_table(table_length, vector<int>(var_count + 1, 0));
    generate_truth_table(truth_table, table_length, var_count);

    string chars;
    for (int i = 0; i < 26; i++)
        if(vars[i])
            chars += 'A' + i;
    
    for (int i = 0; i < table_length; i++)
    {
        truth_table[i][var_count] = eval_formula(replace_with_value(formula, chars, truth_table[i]));
    }
    
    // printing here
    cout << "|";
    for (char c : chars)
        cout << " " << c << " |";
    cout << " = |\n";

    for (int i = 0; i < var_count + 1; i++)
        cout << "|---";
    cout << "|\n";

    for (int i = 0; i < table_length; i++)
    {
        cout << "|";
        for (int j = 0; j < var_count + 1; j++)
            cout << " " << truth_table[i][j] << " |";
        cout << '\n';
    }
} 

int main(int argc, char const *argv[])
{
    if (argc == 2)
    {
        print_truth_table(argv[1]);
        return 0;
    }
    return 0;
}
