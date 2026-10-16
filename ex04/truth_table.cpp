/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   truth_table.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 03:12:53 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/17 01:00:09 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "truth_table.h"

using std::string;

static string get_vars(const string& formula)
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

static void generate_truth_table(vector<vector<int>>& truth_table, int var_count)
{
    int size = truth_table.size();
    
    for (int i = 0; i < size; i++)
        for (int j = 0; j < var_count; j++)
            truth_table[i][j] = (i >> (var_count - j - 1)) & 1; 
}

static string replace_with_value(const string& formula, const string& chars, vector<int>& row_values)
{
    string replaced;
    replaced.reserve(formula.size());
    
    for (char c : formula)
    {
        if (c >= 'A' && c <= 'Z')
        {
            size_t pos = chars.find(c);
            replaced += char (row_values[pos] + '0');
        }
        else
            replaced += c;
    }
         
    return replaced;
}

static void print_table(const vector<vector<int>>& truth_table, const string& chars)
{
    int var_count = chars.size();
    int table_length = truth_table.size();
    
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

void    print_truth_table(const string& formula)
{
    int table_length;     
    int var_count;
    string chars;
    
    chars = get_vars(formula);
    var_count = chars.size();
    table_length = 1 << var_count;
        
    vector<vector<int>> truth_table(table_length, vector<int>(var_count + 1, 0));
    
    generate_truth_table(truth_table, var_count);

    for (int i = 0; i < table_length; i++)
    {
        truth_table[i][var_count] = eval_formula(replace_with_value(formula, chars, truth_table[i]));
    }
    
    print_table(truth_table, chars);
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
