/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   conjunctive_normal_form.cpp                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 18:30:17 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/23 22:27:51 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "conjunctive_normal_form.h"

std::unique_ptr<Node> clone_tree(const Node& node)
{
    std::unique_ptr<Node> left = node.left ? clone_tree(*node.left) : nullptr;
    std::unique_ptr<Node> right = node.right ? clone_tree(*node.right) : nullptr;

    return std::make_unique<Node>(node.symbol, std::move(left), std::move(right));
}

std::unique_ptr<Node> distribute_or(std::unique_ptr<Node> left, std::unique_ptr<Node> right)
{
    if (left->symbol == '&')
    {
        auto first = distribute_or(std::move(left->left), clone_tree(*right));
        auto second = distribute_or(std::move(left->right), std::move(right));

        return std::make_unique<Node>('&', std::move(first), std::move(second));
    }

    if (right->symbol == '&')
    {
        auto first = distribute_or(clone_tree(*left), std::move(right->left));
        auto second = distribute_or(std::move(left), std::move(right->right));

        return std::make_unique<Node>('&', std::move(first), std::move(second));
    }
    
    return std::make_unique<Node>('|', std::move(left), std::move(right));
}

std::unique_ptr<Node> transform_cnf(const Node& node)
{
    if (node.symbol >= 'A' && node.symbol <= 'Z')
        return std::make_unique<Node>(node.symbol);
        
    if (node.symbol == '!')
        return std::make_unique<Node>('!', std::make_unique<Node>(node.left->symbol));
        
    if (node.symbol == '&')
        return std::make_unique<Node>('&', transform_cnf(*node.left), transform_cnf(*node.right));
        
    if (node.symbol == '|')
        return distribute_or(transform_cnf(*node.left), transform_cnf(*node.right));
        
    throw std::runtime_error("Unexpected CNF operator");
}

static void append_clause(const Node& node, string& result)
{
    if (node.left) append_clause(*node.left, result);
    if (node.right) append_clause(*node.right, result);
    result += node.symbol;
}

static void append_clauses(const Node& node, string& result, size_t& count)
{
    if (node.symbol == '&')
    {
        append_clauses(*node.left, result, count);
        append_clauses(*node.right, result, count);
    }
    else
    {
        append_clause(node, result);
        ++count;
    }
}

string conjunctive_normal_form(const string& formula)
{
    std::unique_ptr<Node> tree = parse_formula(formula);
    std::unique_ptr<Node> nnf_tree = transform_nnf(*tree, false);
    std::unique_ptr<Node> cnf_tree = transform_cnf(*nnf_tree);
    
    string result;
    size_t count = 0;
    append_clauses(*cnf_tree, result, count);
    result.append(count - 1, '&');

    return result;
}
