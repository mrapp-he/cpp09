/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 16:09:15 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/12/11 02:09:40 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

int main(int ac, char **av) {
	if (ac < 2)
		return (std::cerr << "Error: missing input file." << '\n', 1);
	if (ac > 2)
		return (std::cerr << "Error: too many arguments." << '\n', 1);
	if (!av[1][0])
		return (std::cerr << "Error: missing input file." << '\n', 1);
	try {
		BitcoinExchange btc(av[1]);
	} catch (const std::runtime_error& error) {
		return (std::cerr << "Error: " << error.what() << '\n', 1);
	}
	return (0);
}
