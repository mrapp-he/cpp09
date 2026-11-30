/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 16:09:26 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/11/12 17:05:27 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

static std::string trim(const std::string& str) {
	std::size_t start = str.find_first_not_of(" \t\r\n");
	std::size_t end;

	if (start == std::string::npos)
		return ("");
	end = str.find_last_not_of(" \t\r\n");
	return (str.substr(start, end - start + 1));
}

BitcoinExchange::BitcoinExchange(void) {
	this->loadDatabase();
}

BitcoinExchange::BitcoinExchange(BitcoinExchange& other) : _container(other._container) {}

BitcoinExchange& BitcoinExchange::operator=(BitcoinExchange& other) {
	if (this != &other)
		this->_container = other._container;
	return (*this);
}

BitcoinExchange::~BitcoinExchange(void) {}

void BitcoinExchange::loadDatabase(void) {
	std::ifstream inputFile("data.csv");
	std::string line, date, value;

	if (!inputFile.is_open()) {
		std::cout << "Error: could not open database file." << std::endl;
		return ;
	}
	std::getline(inputFile, line);
	while (std::getline(inputFile, line)) {
		if (line.empty())
			continue ;
		std::size_t commaPos = line.find(',');
		if (commaPos == std::string::npos)
			continue ;
		date = line.substr(0, commaPos);
		value = line.substr(commaPos + 1);
		this->_container[date] = std::strtod(value.c_str(), NULL);
	}
	inputFile.close();
}

void BitcoinExchange::convert(const std::string& date, double amount) const {
	std::stringstream ss(date);
	bool isLeapYear;
	int year, month, day;
	char dash[2];

	if (date.length() != 10 || date[4] != '-' || date[7] != '-') {
		std::cout << "Error: bad input => " << date << std::endl;
		return ;
	}
	ss >> year >> dash[0] >> month >> dash[1] >> day;
	if (ss.fail() || !ss.eof() || dash[0] != '-' || dash[1] != '-' || year < 0 || month < 1 || month > 12 || day < 1 || day > 31) {
		std::cout << "Error: bad input => " << date << std::endl;
		return ;
	}
	isLeapYear = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
	if (month == 2 && ((isLeapYear && day > 29) || (!isLeapYear && day > 28))) {
		std::cout << "Error: bad input => " << date << std::endl;
		return ;
	}
	if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) {
		std::cout << "Error: bad input => " << date << std::endl;
		return ;
	}
	std::map<std::string, double>::const_iterator it = this->_container.lower_bound(date);
	if (it == this->_container.end() || it->first > date) {
		if (it == this->_container.begin()) {
			std::cout << "Error: bad input => " << date << std::endl;
			return ;
		}
		--it;
	}
	if (amount < 0) {
		std::cout << "Error: not a positive number." << std::endl;
		return ;
	}
	if (amount > 1000) {
		std::cout << "Error: too large a number." << std::endl;
		return ;
	}
	std::cout << date << " => " << amount << " = " << amount * it->second << std::endl;
}

void BitcoinExchange::processInputFile(const std::string& filename) const {
	std::ifstream inputFile(filename.c_str());
	std::string line, date, valueStr;
	std::size_t pipePos;
	char* endPtr;
	double amount;

	if (!inputFile.is_open()) {
		std::cout << "Error: could not open file." << std::endl;
		return ;
	}
	if (!std::getline(inputFile, line)) {
		inputFile.close();
		return ;
	}
	while (std::getline(inputFile, line)) {
		if (line.empty())
			continue ;
		pipePos = line.find('|');
		if (pipePos == std::string::npos) {
			std::cout << "Error: bad input => " << line << std::endl;
			continue ;
		}
		date = trim(line.substr(0, pipePos));
		valueStr = trim(line.substr(pipePos + 1));
		if (date.empty() || valueStr.empty()) {
			std::cout << "Error: bad input => " << line << std::endl;
			continue ;
		}
		amount = std::strtod(valueStr.c_str(), &endPtr);
		if (*endPtr != '\0' || amount != amount) {
			std::cout << "Error: bad input => " << line << std::endl;
			continue ;
		}
		this->convert(date, amount);
	}
	inputFile.close();
}
