/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdsalah <abdsalah@student.42amman.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 22:29:23 by abdsalah          #+#    #+#             */
/*   Updated: 2026/10/31 03:10:52 by abdsalah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "sat.h"
#include <assert.h>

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
            assert(sat("A") == true);
            assert(sat("AB&") == true);
            assert(sat("AB|") == true);
            assert(sat("AB>") == true);
            assert(sat("AA!&") == false);
            assert(sat("AA^") == false);
            assert(sat("AA!|") == true);
            assert(sat("AA=") == true);
        }

    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
    
    return 0;
}
