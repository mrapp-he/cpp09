/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 16:09:26 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/12/11 02:09:54 by mrapp-he         ###   ########.fr       */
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

BitcoinExchange::BitcoinExchange(void) {}

BitcoinExchange::BitcoinExchange(const std::string& filename) {
	std::ifstream dataFile("data.csv");
	std::string line, date, value;

	if (!dataFile.is_open())
		throw std::runtime_error("could not open data file.");
	while (std::getline(dataFile, line)) {
		if (trim(line) == "date,exchange_rate")
			continue;
		if (line.empty())
			continue;
		std::size_t commaPos = line.find(',');
		if (commaPos == std::string::npos)
			continue;
		date = trim(line.substr(0, commaPos));
		value = trim(line.substr(commaPos + 1));
		if (date.empty() || value.empty())
			continue;
		this->_db[date] = std::strtod(value.c_str(), NULL);
	}
	dataFile.close();
	this->processInputFile(filename);
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) : _db(other._db) {}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
	if (this != &other)
		this->_db = other._db;
	return (*this);
}

BitcoinExchange::~BitcoinExchange(void) {}

void BitcoinExchange::convert(const std::string& date, double amount) const {
	char *endPtr;
	long year, month, day;
	int daysPerMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	if (date.length() != 10 || date[4] != '-' || date[7] != '-')
		throw std::runtime_error("bad input => " + date);
	for (int i = 0; i < 10; ++i) {
		if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9'))
			throw std::runtime_error("bad input => " + date);
	}
	year = std::strtol(date.substr(0, 4).c_str(), &endPtr, 10);
	if (*endPtr != '\0')
		throw std::runtime_error("bad input => " + date);
	month = std::strtol(date.substr(5, 2).c_str(), &endPtr, 10);
	if (*endPtr != '\0')
		throw std::runtime_error("bad input => " + date);
	day = std::strtol(date.substr(8, 2).c_str(), &endPtr, 10);
	if (*endPtr != '\0')
		throw std::runtime_error("bad input => " + date);
	if (year < 0 || month < 1 || month > 12 || day < 1 || day > 31)
		throw std::runtime_error("bad input => " + date);
	daysPerMonth[1] += (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
	if (day > daysPerMonth[month - 1])
		throw std::runtime_error("bad input => " + date);
	std::map<std::string, double>::const_iterator it = this->_db.lower_bound(date);
	if (it == this->_db.begin() && it->first > date)
		throw std::runtime_error("bad input => " + date);
	if (it == this->_db.end() || it->first > date)
		--it;
	if (amount < 0)
		throw std::runtime_error("not a positive number.");
	if (amount > 1000)
		throw std::runtime_error("too large a number.");
	std::cout << date << " => " << amount << " = " << amount * it->second << '\n';
}

void BitcoinExchange::processInputFile(const std::string& filename) const {
	std::ifstream inputFile(filename.c_str());
	std::string line, date, valueStr;
	std::size_t pipePos;
	char* endPtr;
	double amount;

	if (!inputFile.is_open())
		throw std::runtime_error("could not open input file.");
	while (std::getline(inputFile, line)) {
		try {
			if (trim(line) == "date | value")
				continue;
			if (line.empty())
				continue;
			pipePos = line.find('|');
			if (pipePos == std::string::npos)
				throw std::runtime_error("bad input => " + line);
			date = trim(line.substr(0, pipePos));
			valueStr = trim(line.substr(pipePos + 1));
			if (date.empty() || valueStr.empty())
				throw std::runtime_error("bad input => " + line);
			amount = std::strtod(valueStr.c_str(), &endPtr);
			if (*endPtr != '\0' || amount != amount)
				throw std::runtime_error("bad input => " + line);
			this->convert(date, amount);
		} catch (const std::runtime_error& error) {
			std::cout << "Error: " << error.what() << '\n';
		}
	}
	inputFile.close();
}
