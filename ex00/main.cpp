/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 16:09:15 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/11/10 19:20:49 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

int main(int ac, char **av) {
	if (ac < 2)
		return (std::cerr << "Error: missing input file." << std::endl, 1);
	if (ac > 2)
		return (std::cerr << "Error: too many arguments." << std::endl, 1);
	if (ac == 2 && !av[1][0])
		return (std::cerr << "Error: could not open file." << std::endl, 1);
	BitcoinExchange btc;
	btc.processInputFile(av[1]);
	return (0);
}
