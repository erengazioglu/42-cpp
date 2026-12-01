/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:26 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/01 17:49:50 by egaziogl         ###   ########.fr       */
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
	std::istringstream iss(_raw);
	std::vector<int> data;
	int i;
	while (iss >> i) {
		if (i < 0) throw BadIntegerException();
		data.push_back(i);
	}
	if (!iss.eof()) throw BadInputException();
	if (data.empty()) throw EmptyInputException();
	for (std::vector<int>::const_iterator it = data.begin(); it != data.end(); it++)
		std::cout << *it << ' ';
	std::cout << '\n';
}

void	PmergeMe::sortDeque() {
	std::istringstream iss(_raw);
	std::deque<int> data;
	int i;
	while (iss >> i) {
		if (i < 0) throw BadIntegerException();
		data.push_back(i);
	}
	if (!iss.eof()) throw BadInputException();
	if (data.empty()) throw EmptyInputException();
	for (std::deque<int>::const_iterator it = data.begin(); it != data.end(); it++)
		std::cout << *it << ' ';
	std::cout << '\n';
}