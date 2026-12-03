/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:26 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/03 01:05:15 by egaziogl         ###   ########.fr       */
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
	std::vector<t_item> data;
	int val;
	int i = 0;
	while (iss >> val) {
		if (val < 0) throw BadIntegerException();
		t_item item = {i++ / 2, val};
		data.push_back(item);
	}
	if (!iss.eof()) throw BadInputException();
	if (data.empty()) throw EmptyInputException();
	for (t_vit it = data.begin(); it != data.end(); it++)
		std::cout << *it << ' ';
	std::cout << "\n\n";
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

std::vector<t_item> PmergeMe::_fordJohnson(const std::vector<t_item>& input) {
	int count = input.size();
	if (count == 1) {
		std::cout << input[0] << '\n';
		return input;
	}
	t_item leftover = {-1, -1};
	if (count % 2)
		leftover = input.back();
	std::vector<t_pair> pairs;
	std::vector<t_item> winners;
	// int i = 0;
	for (t_vit it = input.begin(); it + 1 < input.end(); it += 2) {
		t_pair p;
		if (it->val > (it + 1)->val) {
			p.winner = *it;
			p.loser = *(it + 1);
		} else {
			p.winner = *(it + 1);
			p.loser = *it;
		}
		pairs.push_back(p);
	}
	for (std::vector<t_pair>::const_iterator it = pairs.begin(); it < pairs.end(); it++) {
		std::cout << *it << '\n';
		winners.push_back(it->winner);
	}
	if (leftover.val != -1)
		std::cout << YEL << "leftover: " << leftover << '\n' << RST;
	else
		std::cout << YEL << "no leftover\n" << RST;
		
	std::cout << '\n';
	
	std::vector<t_item> sorted = _fordJohnson(winners);
	return input;
		// std::vector<t_item> result;
	
}

std::ostream& operator<<(std::ostream& os, const t_item& item) {
	return os << item.val << '(' << item.idx << ')';
}
std::ostream& operator<<(std::ostream& os, const t_pair& pair) {
	return os << pair.winner << '|' << pair.loser;
}