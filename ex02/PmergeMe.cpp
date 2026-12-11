/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 20:30:00 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/12/11 16:42:13 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

PmergeMe::PmergeMe(void) {}

PmergeMe::PmergeMe(int ac, char **av) {
	for (int i = 1; i < ac; ++i) {
		std::string token(av[i]);
		if (token.empty())
			throw std::runtime_error("empty argument token");
		char *end = NULL;
		long value = std::strtol(token.c_str(), &end, 10);
		if (*end != '\0')
			throw std::runtime_error("invalid integer token: " + token);
		if (value <= 0)
			throw std::runtime_error("value must be a positive integer: " + token);
		if (value > INT_MAX)
			throw std::runtime_error("value out of int range: " + token);
		this->_vector.push_back(static_cast<int>(value));
		this->_deque.push_back(static_cast<int>(value));
	}
	this->print("Before: ", this->_vector);
	std::vector<int> sortedVector;
	std::deque<int> sortedDeque;
	double vectorUs = this->timeFordJohnson<std::vector<int> >(this->_vector, sortedVector);
	double dequeUs = this->timeFordJohnson<std::deque<int> >(this->_deque, sortedDeque);
	this->print("After:  ", sortedVector); 
	std::cout << "Time to process a range of " << this->_vector.size() << " elements with std::vector : " << vectorUs << " us" << '\n';
	std::cout << "Time to process a range of " << this->_deque.size() << " elements with std::deque  : " << dequeUs << " us" << '\n';
}

PmergeMe::PmergeMe(const PmergeMe& other) : _vector(other._vector), _deque(other._deque) {}

PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
	if (this != &other) {
		this->_vector = other._vector;
		this->_deque = other._deque;
	}
	return (*this);
}

PmergeMe::~PmergeMe(void) {}

void PmergeMe::print(const std::string& when, const std::vector<int>& values) const {
	std::cout << when;
	for (std::size_t i = 0; i < values.size(); ++i) {
		std::cout << values[i];
		if (i + 1 < values.size())
			std::cout << " ";
	}
	std::cout << '\n';
}

std::vector<std::size_t> PmergeMe::jacobsthalSequence(std::size_t count) const {
    std::vector<std::size_t> order;

    order.reserve(count);

    if (count == 0)
        return order;

    order.push_back(1);

    std::size_t previous = 1;
    std::size_t j_prev = 1;
    std::size_t j = 3;

    while (previous < count) {
        const std::size_t upper = std::min(j, count);

        for (std::size_t i = upper; i > previous; --i)
            order.push_back(i);

        previous = upper;
        if (previous == count)
            break;

        if (j_prev > (count - j) / 2)
            j = count;
        else {
            const std::size_t next = j + 2 * j_prev;
            j_prev = j;
            j = next;
        }
    }
	return (order);
}
