/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 20:30:00 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/12/02 03:13:16 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

int main(int ac, char **av) {
	try {
		PmergeMe pmerge;
		pmerge.run(ac, av);
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << '\n';
		return (1);
	}
	return (0);
}
