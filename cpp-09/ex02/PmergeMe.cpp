/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:26 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/04 17:09:23 by egaziogl         ###   ########.fr       */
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
	return input;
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