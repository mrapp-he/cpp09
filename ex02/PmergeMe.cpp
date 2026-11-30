/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 20:30:00 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/11/17 22:39:25 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

PmergeMe::PmergeMe(void) {}

PmergeMe::PmergeMe(const PmergeMe& other) : _vector(other._vector), _deque(other._deque) {}

PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
	if (this != &other) {
		this->_vector = other._vector;
		this->_deque = other._deque;
	}
	return (*this);
}

PmergeMe::~PmergeMe(void) {}

void PmergeMe::parseInput(int ac, char **av) {
	if (ac < 2)
		throw std::runtime_error("Error: missing input sequence");
	for (int i = 1; i < ac; ++i) {
		std::string token(av[i]);
		if (token.empty())
			throw std::runtime_error("Error: empty argument token");
		char *end = NULL;
		long value = std::strtol(token.c_str(), &end, 10);
		if (*end != '\0')
			throw std::runtime_error("Error: invalid integer token: " + token);
		if (value <= 0)
			throw std::runtime_error("Error: value must be a positive integer: " + token);
		if (value > INT_MAX)
			throw std::runtime_error("Error: value out of int range: " + token);
		this->_vector.push_back(static_cast<int>(value));
		this->_deque.push_back(static_cast<int>(value));
	}
}

void PmergeMe::printBefore(void) const {
	std::cout << "Before: ";
	for (std::size_t i = 0; i < this->_vector.size(); ++i) {
		std::cout << this->_vector[i];
		if (i + 1 < this->_vector.size())
			std::cout << " ";
	}
	std::cout << std::endl;
}

void PmergeMe::printAfter(const std::vector<int>& sorted) const {
	std::cout << "After:  ";
	for (std::size_t i = 0; i < sorted.size(); ++i) {
		std::cout << sorted[i];
		if (i + 1 < sorted.size())
			std::cout << " ";
	}
	std::cout << std::endl;
}

std::vector<std::size_t> PmergeMe::buildInsertionOrder(std::size_t count) const {
	std::vector<std::size_t> order;
	if (count == 0)
		return order;

	order.push_back(1);
	std::size_t prev = 1;
	std::size_t j0 = 1;
	std::size_t j1 = 1;

	while (prev < count) {
		std::size_t j2 = j1 + 2 * j0;
		j0 = j1;
		j1 = j2;

		if (j1 <= prev)
			continue;

		std::size_t upper = j1;
		if (upper > count)
			upper = count;

		for (std::size_t idx = upper; idx > prev; --idx)
			order.push_back(idx);
		prev = upper;
	}
	return order;
}

void PmergeMe::run(int ac, char **av) {
	this->_vector.clear();
	this->_deque.clear();
	parseInput(ac, av);

	printBefore();

	std::vector<int> sortedVector;
	std::deque<int> sortedDeque;
	double vectorUs = timeFordJohnson<std::vector<int> >(this->_vector, sortedVector);
	double dequeUs = timeFordJohnson<std::deque<int> >(this->_deque, sortedDeque);

	printAfter(sortedVector);

	std::cout << "Time to process a range of " << this->_vector.size() << " elements with std::vector : " << vectorUs << " us" << std::endl;
	std::cout << "Time to process a range of " << this->_deque.size() << " elements with std::deque  : " << dequeUs << " us" << std::endl;
}
