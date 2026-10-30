/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   negation_normal_form.cpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 01:54:18 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/23 20:31:54 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "conjunctive_normal_form.h"

std::unique_ptr<Node> transform_nnf(const Node& node, bool negated)
{
    if (node.symbol >= 'A' && node.symbol <= 'Z')
    {
        auto variable = std::make_unique<Node>(node.symbol);

        if (negated)
            return std::make_unique<Node>('!', std::move(variable));
        return variable;
    }

    if (node.symbol == '!')
        return transform_nnf(*node.left, !negated);

    if (node.symbol == '&' || node.symbol == '|')
    {
        char op = node.symbol;
        if (negated)
            op = (op == '&') ? '|' : '&';

        return std::make_unique<Node>(op, transform_nnf(*node.left, negated), transform_nnf(*node.right, negated));
    }

    if (node.symbol == '>')
        return std::make_unique<Node>(negated ? '&' : '|', transform_nnf(*node.left, !negated), transform_nnf(*node.right, negated));

    if (node.symbol == '^')
    {
        return std::make_unique<Node>(
            '|',
            std::make_unique<Node>('&', transform_nnf(*node.left, false), transform_nnf(*node.right, !negated)),
            std::make_unique<Node>('&', transform_nnf(*node.left, true), transform_nnf(*node.right, negated))
        );
    }
    
    if (node.symbol == '=')
    {
        return std::make_unique<Node>(
            '|',
            std::make_unique<Node>('&', transform_nnf(*node.left, false), transform_nnf(*node.right, negated)),
            std::make_unique<Node>('&', transform_nnf(*node.left, true), transform_nnf(*node.right, !negated))
        );
    }

    throw std::runtime_error("unkown operator");
}