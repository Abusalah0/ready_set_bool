/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   boolean_eval.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/16 01:34:36 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/16 03:08:56 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <memory>
#include <utility>

using std::string, std::unique_ptr, std::vector, std::move, std::make_unique, std::cout;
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

unique_ptr<Node> parse_formula(const string& rpn)
{
    vector<unique_ptr<Node>> stack;
    
    for (char c: rpn)
    {
        if (c == '1' || c == '0')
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
            if (stack.size() < 1)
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

bool evaluate(const Node& node)
{
    switch (node.symbol)
    {
        case '1':
            return true;
        case '0':
            return false;
        case '&':
            return evaluate(*node.left) && evaluate(*node.right);
        case '|':
            return evaluate(*node.left) || evaluate(*node.right);
        case '!':
            return !evaluate(*node.left);
        case '>':
            return !evaluate(*node.left) || evaluate(*node.right);
        case '=':
            return evaluate(*node.left) == evaluate(*node.right);
        case '^':
            return evaluate(*node.left) != evaluate(*node.right);

        default:
            throw std::runtime_error("Invalid AST node");
    }
}

bool eval_formula(const string& formula)
{
    unique_ptr<Node> tree;
    
    tree = parse_formula(formula);
    return evaluate(*tree);
}

int main(int argc, char const *argv[])
{
    if (argc == 2)
        cout << argv[1] <<" evaluates to :" << eval_formula(argv[1]) << std::endl;  
    else
    {
        int failures = 0;

        auto test = [&](string formula, bool expected) {
            bool r = eval_formula(formula);
            if (r == expected)
                cout << "OK: " << formula << " = " << r << '\n';
            else
            {
                cout << "FAIL: " << formula  << " expected " << expected << " got " << r << '\n';
                ++failures;
            }
        };

        test("10&", 0);
        test("10|", 1);
        test("11>", 1);
        test("10=", 0);
        test("1011||=", 1);
        
        // NOT
        test("1!", false);
        test("0!", true);
        test("1!!", true);

        // XOR
        test("10^", true);
        test("11^", false);
        test("00^", false);

        // Implication
        test("10>", false);
        test("01>", true);
        test("00>", true);

        // Equivalence
        test("11=", true);
        test("00=", true);

        // Nested expressions
        test("10&!", true);
        test("10|!", false);
        test("101|&", true);
        test("10&1|", true);

        if (failures)
            cout << failures << " test(s) failed\n";

        if (failures)
            return (1);
    }
    return 0;
}
