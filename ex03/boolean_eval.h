#pragma once
/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   boolean_eval.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 14:30:28 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/16 14:32:12 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <memory>
#include <utility>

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

bool eval_formula(const std::string& formula);
