/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 20:20:00 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/12/02 03:13:14 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

RPN::RPN(void) {}

RPN::RPN(std::string expression) {
	for (size_t i = 0; i < expression.length(); ++i) {
		char c = expression[i];
		if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
			continue;
		if (c >= '0' && c <= '9') {
			this->_container.push_back(c - '0');
			continue;
		}
		if (c == '+' || c == '-' || c == '*' || c == '/') {
			if (this->_container.size() < 2) {
				std::cerr << "Error: Not enough operands" << '\n';
				std::exit(1);
			}
			int right = this->_container.back();
			this->_container.pop_back();
			int left = this->_container.back();
			this->_container.pop_back();
			switch (c) {
				case '+':
					this->_container.push_back(left + right);
					break;
				case '-':
					this->_container.push_back(left - right);
					break;
				case '*':
					this->_container.push_back(left * right);
					break;
				case '/':
					if (right == 0) {
						std::cerr << "Error: Division by zero" << '\n';
						std::exit(1);
					}
					this->_container.push_back(left / right);
					break;
			}
			continue;
		}
		std::cerr << "Error: Invalid token" << '\n';
		std::exit(1);
	}
	if (this->_container.size() != 1) {
		std::cerr << "Error: Invalid expression" << '\n';
		std::exit(1);
	}
	std::cout << this->_container.back() << '\n';
}

RPN::RPN(const RPN& other) : _container(other._container) {}

RPN& RPN::operator=(const RPN& other) {
	if (this != &other)
		this->_container = other._container;
	return (*this);
}

RPN::~RPN(void) {}
