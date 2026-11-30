/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 20:20:00 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/11/10 19:20:40 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

int main(int ac, char **av) {
	if (ac < 2)
		return (std::cerr << "Error: Missing argument" << std::endl, 1);
	else if (ac > 2)
		return (std::cerr << "Error: Too many arguments" << std::endl, 1);
	RPN rpn(av[1]);
	return (0);
}
