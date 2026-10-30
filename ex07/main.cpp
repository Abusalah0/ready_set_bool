/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 22:29:23 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/30 22:35:18 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sat.h"

int main(int argc, char const *argv[])
{
    try
    {
        if (argc == 2)
        {
            if (sat(argv[1]))
                std::cout << "true\n";
            else
                std::cout << "false\n";
                
        }
        else
        {
           
        }

    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    return 0;
}
