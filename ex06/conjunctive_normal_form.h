#pragma once
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   conjunctive_normal_form.h                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 14:29:23 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/30 22:38:28 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <algorithm>
#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <memory>
#include <utility>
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
std::unique_ptr<Node> transform_nnf(const Node& node, bool negated);
string conjunctive_normal_form(const string& formula);
