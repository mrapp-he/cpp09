/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 16:09:23 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/12/11 02:09:48 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <map>
# include <string>
# include <sstream>
# include <cstdlib>
# include <fstream>
# include <iostream>
# include <stdexcept>

class BitcoinExchange {
	private:
		std::map<std::string, double> _db;
		void processInputFile(const std::string& filename) const;
		void convert(const std::string& date, double amount) const;
	public:
		BitcoinExchange(void);
		BitcoinExchange(const std::string& filename);
		BitcoinExchange(const BitcoinExchange& other);
		BitcoinExchange& operator=(const BitcoinExchange& other);
		~BitcoinExchange(void);
};

#endif
