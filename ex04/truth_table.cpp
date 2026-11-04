/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   truth_table.cpp                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 03:12:53 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/22 16:35:25 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "truth_table.h"
#include <array>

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
    }
    
    print_table(truth_table, chars);
} 

int main(int argc, char const *argv[])
{
    try
    {
        if (argc == 2)
        {
            print_truth_table(argv[1]);
        }
        else
        {
            print_truth_table("AB&C|");
        }

    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
    
    return 0;
}
