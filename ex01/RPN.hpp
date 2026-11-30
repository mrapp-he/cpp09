/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 20:20:00 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/11/10 19:59:08 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
# define RPN_HPP

# include <list>
# include <string>
# include <cstdlib>
# include <iostream>

class RPN {
	private:
		std::list<int> _container;
	public:
		RPN(void);
		RPN(std::string expression);
		RPN(const RPN& other);
		RPN& operator=(const RPN& other);
		~RPN(void);
};

#endif
