/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:26 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/04 16:52:30 by egaziogl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"



PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(int argc, char** argv) {
	std::ostringstream oss;
	for (int i = 1; i < argc; i++)
		oss << argv[i] << ' ';
	_raw = oss.str();
}

PmergeMe::PmergeMe(const PmergeMe& src) : _raw(src._raw) {}

PmergeMe::~PmergeMe() {}

PmergeMe& PmergeMe::operator=(const PmergeMe& src) {
	if (&src != this)
		_raw = src._raw;
	return *this;
}

const char* PmergeMe::BadIntegerException::what() const throw() {
	return "Bad integer value";
}
const char* PmergeMe::BadInputException::what() const throw() {
	return "Non-numeric input value";
}
const char* PmergeMe::EmptyInputException::what() const throw() {
	return "Empty input";
}

void	PmergeMe::sortVector() {

	// start timing here
	std::istringstream iss(_raw);
	std::vector<t_item2> data;
	int val;
	while (iss >> val) {
		if (val < 0) throw BadIntegerException();
		t_item2 item;
		item.value = val;
		data.push_back(item);
	}
	if (!iss.eof()) throw BadInputException();
	if (data.empty()) throw EmptyInputException();
	data = _fordJohnson(data);
}

void	PmergeMe::sortList() {
	std::istringstream iss(_raw);
	std::list<int> data;
	int i;
	while (iss >> i) {
		if (i < 0) throw BadIntegerException();
		data.push_back(i);
	}
	if (!iss.eof()) throw BadInputException();
	if (data.empty()) throw EmptyInputException();
	for (std::list<int>::const_iterator it = data.begin(); it != data.end(); it++)
		std::cout << *it << ' ';
	std::cout << "\n\n";
}

std::vector<t_item2> PmergeMe::_fordJohnson(std::vector<t_item2>& input) {
	// int count = input.size();
	if (input.size() == 1)
		return input;
	std::vector<t_item2> winners;
	// memory can be optimized by holding pointers instead
	for (int i = 0; i + 1 < input.size(); i += 2) {
		winners.push_back(
			input[i].value > input[i + 1].value
			? input[i]
			: input[i + 1]
		);
		winners.back().idx.push_back(i);
	}
	winners = _fordJohnson(winners);
	
	// build main chain
	std::vector<t_item2> chain;
	chain.push_back(
		input[winners[0].idx.back() ^ 1]
	); // flips last bit => +1 if even, -1 if odd
	for (int i = 0; i < winners.size(); i++) {
		chain.push_back(input[
			winners[i].idx.back()
		]);
	}
	
	// insert remaining losers (implement with jacobsthal)
	for (size_t i = 1; i < winners.size(); i++) {
		int winner_idx	= winners[i].idx.back(); 
		int loser_idx	= winner_idx % 2
			? winner_idx - 1
			: winner_idx + 1;
		for (size_t j = winner_idx - 1; j >= 0; j--) {
			if (input[loser_idx].value > input[j].value)
				// ...
		}
	}
	
	// if (count % 2)
	// 	leftover = input.back();
	// std::vector<t_pair> pairs;
	// std::vector<t_item> winners;
	// for (t_vit it = input.begin(); it + 1 < input.end(); it += 2) {
	// 	t_pair p;
	// 	if (it->val > (it + 1)->val) {
	// 		p.winner = *it;
	// 		p.loser = *(it + 1);
	// 	} else {
	// 		p.winner = *(it + 1);
	// 		p.loser = *it;
	// 	}
	// 	pairs.push_back(p);
	// }
	// int i = 0;
	// for (std::vector<t_pair>::iterator it = pairs.begin(); it < pairs.end(); it++) {
	// 	std::cout << *it << '\n';
	// 	winners.push_back(it->winner);
	// 	winners.back().idx = i++;
	// }
	// if (leftover.val != -1)
	// 	std::cout << YEL << "leftover: " << leftover << '\n' << RST;
	// else
	// 	std::cout << YEL << "no leftover\n" << RST;
	// std::cout << '\n';
	// std::vector<t_item> sorted = _fordJohnson(winners);
	
	// std::vector<t_item> result;
	// std::cout << "lowest winner: " << sorted[0] << '\n';
	// result.push_back(pairs[sorted[0].idx].loser);
	// std::cout << "inserted b1: " << pairs[sorted[0].idx].loser << '\n';
	// // result.insert(result.end(), sorted.begin(), sorted.end());
	// for (t_vit it = sorted.begin(); it < sorted.end(); it++) {
	// 	result.push_back(pairs[it->idx].winner);
	// }
	// std::cout << "main chain: " << result << '\n';
	
	// for (size_t i = 3; _jacobsthal(i - 1) < pairs.size(); i++) {
	// 	size_t begin = _jacobsthal(i);
	// 	std::cout << 
	// 		"checking jacobsthal [" <<
	// 		_jacobsthal(i) << '-' << _jacobsthal(i - 1)
	// 		<< ") (size: " << pairs.size() << ")\n";
	// 	while (begin >= pairs.size())
	// 		begin--;
	// 	while (begin >= _jacobsthal(i - 1)) {
	// 		std::cout << "inserting " << pairs[begin].loser << '\n';
	// 		begin--;
	// 	}
	// }

	// std::cout << "---\n";
	// return result;
	
}

unsigned int PmergeMe::_jacobsthal(size_t n) {
	static std::vector<unsigned int> cache(2);
	cache[1] = 1;
	if (n >= cache.size())
		cache.push_back(_jacobsthal(n - 2) * 2 + _jacobsthal(n - 1));
	return (cache[n]);
}

std::ostream& operator<<(std::ostream& os, const t_item& item) {
	return os << item.val << '(' << item.idx << ')';
}
std::ostream& operator<<(std::ostream& os, const t_pair& pair) {
	return os << pair.winner << '|' << pair.loser;
}