#pragma once
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sat.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 14:29:23 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/31 03:17:15 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <algorithm>
#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <memory>
#include <array>
#include <set>

struct Node {
    char symbol;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    Node(char symbol,
         std::unique_ptr<Node> left = nullptr,
         std::unique_ptr<Node> right = nullptr)
        : symbol(symbol),
          left(std::move(left)),
          right(std::move(right)) {}
};

using std::string, std::unique_ptr, std::vector, std::move, std::make_unique, std::cout;

unique_ptr<Node> parse_formula(const string& rpn);
bool evaluate(const Node& node, const std::array<bool, 26>& vars);
string get_vars(const string& formula);
void generate_truth_table(vector<vector<int>>& truth_table, int var_count);
vector<int> eval_set(const string& formula, const vector<vector<int>>& sets);