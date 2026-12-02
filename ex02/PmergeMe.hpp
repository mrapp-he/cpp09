/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrapp-he <mrapp-he@student.42lisboa.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 20:30:00 by mrapp-he          #+#    #+#             */
/*   Updated: 2026/12/02 03:21:33 by mrapp-he         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <ctime>
# include <deque>
# include <string>
# include <vector>
# include <sstream>
# include <cstdlib>
# include <cstddef>
# include <climits>
# include <iostream>
# include <stdexcept>
# include <algorithm>

typedef struct s_pair {
	int small;
	int large;
}	t_pair;

class PmergeMe {
	private:
		std::vector<int> _vector;
		std::deque<int> _deque;

		void parseInput(int ac, char **av);
		void printBefore(void) const;
		void printAfter(const std::vector<int>& sorted) const;
		std::vector<std::size_t> buildInsertionOrder(std::size_t count) const;

		template <typename Container>
		void binaryInsert(Container& chain, int value, std::size_t begin, std::size_t end) const;
		template <typename Container>
		Container fordJohnson(const Container& input) const;
		template <typename Container>
		double timeFordJohnson(const Container& source, Container& out) const;
	public:
		PmergeMe(void);
		PmergeMe(const PmergeMe& other);
		PmergeMe& operator=(const PmergeMe& other);
		~PmergeMe(void);
		void run(int ac, char **av);
};

template <typename Container>
void PmergeMe::binaryInsert(Container& chain, int value, std::size_t begin, std::size_t end) const {
	while (begin < end) {
		std::size_t mid = begin + (end - begin) / 2;
		if (value < chain[mid])
			end = mid;
		else
			begin = mid + 1;
	}
	chain.insert(chain.begin() + begin, value);
}

template <typename Container>
Container PmergeMe::fordJohnson(const Container& input) const {
	const std::size_t n = input.size();
	if (n <= 1)
		return (input);

	std::vector<t_pair> pairs;
	std::size_t i = 0;
	for (; i + 1 < n; i += 2) {
		int x = input[i];
		int y = input[i + 1];
		if (y < x) {
			int temp = x;
			x = y;
			y = temp;
		}
		t_pair pair = {x, y};
		pairs.push_back(pair);
	}
	Container largeValues;
	for (std::size_t j = 0; j < pairs.size(); ++j)
		largeValues.push_back(pairs[j].large);

	Container sortedLarge = fordJohnson<Container>(largeValues);

	std::vector<t_pair> remainingPairs(pairs);
	std::vector<t_pair> orderedPairs;
	for (std::size_t j = 0; j < sortedLarge.size(); ++j) {
		for (std::size_t k = 0; k < remainingPairs.size(); ++k) {
			if (remainingPairs[k].large == sortedLarge[j]) {
				orderedPairs.push_back(remainingPairs[k]);
				remainingPairs.erase(remainingPairs.begin() + k);
				break;
			}
		}
	}

	Container chain = sortedLarge;
	if (!orderedPairs.empty()) {
		std::size_t partnerPos = 0;
		while (partnerPos < chain.size() && chain[partnerPos] != orderedPairs[0].large)
			++partnerPos;
		binaryInsert<Container>(chain, orderedPairs[0].small, 0, partnerPos);

		std::vector<std::size_t> order = buildInsertionOrder(orderedPairs.size() - 1);
		for (std::size_t idx = 0; idx < order.size(); ++idx) {
			std::size_t pairIndex = order[idx];
			if (pairIndex >= orderedPairs.size())
				continue;
			partnerPos = 0;
			while (partnerPos < chain.size() && chain[partnerPos] != orderedPairs[pairIndex].large)
				++partnerPos;
			binaryInsert<Container>(chain, orderedPairs[pairIndex].small, 0, partnerPos);
		}
	}

	if (n % 2 != 0)
		binaryInsert<Container>(chain, input[n - 1], 0, chain.size());
	return (chain);
}

template <typename Container>
double PmergeMe::timeFordJohnson(const Container& source, Container& out) const {
	std::clock_t start = std::clock();
	out = fordJohnson<Container>(source);
	std::clock_t end = std::clock();
	return (static_cast<double>(end - start) * 1000000.0 / CLOCKS_PER_SEC);
}

#endif
