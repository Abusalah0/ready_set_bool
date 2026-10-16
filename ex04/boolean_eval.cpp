/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   boolean_eval.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 01:34:36 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/17 01:31:34 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "truth_table.h"
#include <array>

unique_ptr<Node> parse_formula(const string& rpn)
{
    vector<unique_ptr<Node>> stack;
    
    for (char c: rpn)
    {
        if (c == '1' ||
            c == '0' ||
            (c >= 'A' && c <= 'Z'))
            stack.push_back(std::make_unique<Node>(c));
        else if (c == '&' 
            || c == '|' 
            || c == '^' 
            || c == '>' 
            || c == '=')
        {
            // a binary operator needs 2 operand
            if (stack.size() < 2)
                throw std::runtime_error("insuffecient number of operands");

            auto r = move(stack.back());
            stack.pop_back();
            auto l = move(stack.back());
            stack.pop_back();

            stack.push_back(make_unique<Node>(c, move(l), move(r)));
        }
        // unary operator
        else if (c == '!')
        {
            if (stack.empty())
                throw std::runtime_error("insuffecient number of operands");

            auto l = move(stack.back());
            stack.pop_back();

            stack.push_back(make_unique<Node>(c, move(l)));

        }
        else
            throw std::runtime_error("unkown symbols");
    }

    // only the tree is in the stack
    if (stack.size() != 1)
        throw std::runtime_error("Invalid expression");

    return move(stack.back());
}

bool evaluate(const Node& node, const std::array<bool, 26>& vars)
{
     if (node.symbol >= 'A' && node.symbol <= 'Z')
        return vars[node.symbol - 'A'];

    switch (node.symbol)
    {
        case '1':
            return true;
        case '0':
            return false;
        case '&':
            return evaluate(*node.left, vars) && evaluate(*node.right, vars);
        case '|':
            return evaluate(*node.left, vars) || evaluate(*node.right, vars);
        case '!':
            return !evaluate(*node.left, vars);
        case '>':
            return !evaluate(*node.left, vars) || evaluate(*node.right, vars);
        case '=':
            return evaluate(*node.left, vars) == evaluate(*node.right, vars);
        case '^':
            return evaluate(*node.left, vars) != evaluate(*node.right, vars);

        default:
            throw std::runtime_error("Invalid AST node");
    }
}
