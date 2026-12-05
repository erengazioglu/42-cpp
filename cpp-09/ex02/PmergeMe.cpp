/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:26 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/05 14:54:12 by egaziogl         ###   ########.fr       */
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
	std::vector<t_num> input;
	int val;
	while (iss >> val) {
		if (val < 0) throw BadIntegerException();
		t_num item;
		item.value = val;
		input.push_back(item);
	}
	if (!iss.eof()) throw BadInputException();
	if (input.empty()) throw EmptyInputException();
	
	// prepare the input for _fordJohnson;
	std::vector<t_num*> unsorted;
	for (
		std::vector<t_num>::iterator it = input.begin();
		it != input.end();
		++it
	) unsorted.push_back(&(*it));

	unsorted = _fordJohnson(unsorted);
	// finish timing here
	std::cout << "sorted array: " << unsorted << '\n';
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

std::vector<t_num*> PmergeMe::_fordJohnson(std::vector<t_num*>& input) {
	if (input.size() == 1)
		return input;
	std::vector<t_num*> winners;
	int i = 0;
	for (
		std::vector<t_num*>::iterator it = input.begin();
		it + 1 < input.end();
		it += 2
	) {
		if ((*it)->value >= ((*(it + 1))->value)) {
			(*it)->idx.push_back(i);
			winners.push_back(*it);
		}
		else {
			(*(it + 1))->idx.push_back(i + 1);
			winners.push_back(*(it + 1)); 
		}
		i += 2;
	}
	std::cout << winners << '\n';
	winners = _fordJohnson(winners);
	std::vector<t_num*> chain;
	chain.push_back(
		input[winners[0]->idx.back() ^ 1] // add loser 0
	);
	winners[0]->idx.pop_back();
	chain.insert(chain.end(), winners.begin(), winners.end());
	
	std::vector<t_num*> losers;
	for (
		std::vector<t_num*>::iterator it = winners.begin() + 1;
		it < winners.end();
		++it
	) {
		losers.push_back(input[(*it)->idx.back() ^ 1]); // retrieve each winner's loser from input
		(*it)->idx.pop_back();
	}
	if (input.size() % 2)
		losers.push_back(input.back());

	std::cout << GRN << winners << RST << '\n';
	for (size_t i = 3; _jacobsthal(i - 1) < losers.size() + 2; i++) {
		for (size_t j = _jacobsthal(i); j > _jacobsthal(i - 1); j--)
			if (j < losers.size() + 2) {
				std::cout << YEL 
					<< "b" << j 
					<< " = " << losers[j - 2]->value
					<< RST << ", ";
				if (j - 1 < winners.size()) {
					std::cout << CYN << "a" << j << " = " << winners[j - 1]->value << RST << ' ';
					std::cout << "insert before " << (*std::upper_bound(
						chain.begin(),
						std::find(chain.begin(), chain.end(), winners[j - 1]),
						losers[j - 2]
					))->value << '\n';
				}
				else {
					std::cout << CYN << "(leftover)" << RST << ' ';
					if (std::upper_bound(chain.begin(), chain.end(), losers[j - 2]) == chain.end())
						std::cout << "insert at the end\n";
					else
						std::cout << "insert before " << (*std::upper_bound(
							chain.begin(),
							chain.end(),
							losers[j - 2]
						))->value << '\n';
				}
			}
	}
	
	// TODO: binary-insert pend into chain in Jacobsthal order.
	// Appended unsorted for now so every element survives the recursion.
	chain.insert(chain.end(), losers.begin(), losers.end());
	return chain;
}

unsigned int PmergeMe::_jacobsthal(size_t n) {
	static std::vector<unsigned int> cache(2);
	cache[1] = 1;
	if (n >= cache.size())
		cache.push_back(_jacobsthal(n - 2) * 2 + _jacobsthal(n - 1));
	return (cache[n]);
}

std::ostream& operator<<(std::ostream& os, const t_num& item) {
	os << item.value << '(';
	for (
		std::vector<int>::const_iterator it = item.idx.begin();
		it != item.idx.end();
		++it
	) os << *it << ' ';
	return os << ')';
}