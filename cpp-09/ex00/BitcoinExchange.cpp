/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:56:35 by egaziogl          #+#    #+#             */
/*   Updated: 2026/11/29 00:44:35 by egaziogl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& src) 
	: std::vector<t_row>(src) {
}

BitcoinExchange::~BitcoinExchange() {
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& src) {
	std::vector<t_row>::operator=(src);
	return *this;
}

void BitcoinExchange::parse(std::istream& s) {
	std::string line;
	t_row row;
	while (std::getline(s, line)) {
		std::istringstream iss(line);
		char sep[3];
		iss	>> row.year		>> sep[0]
			>> row.month	>> sep[1]
			>> row.day		>> sep[2]
			>> row.value;
		if (!iss 
			|| row.year <= 1000
			|| row.month <= 0 || row.month > 12
			|| row.day <= 0 || row.day > 31
			|| sep[0] != '-' || sep[1] != '-'
			|| sep[2] != ','
		) {
			std::cout << RED
			<< line << '\n' << RST;
		}
		this->push_back(row);
		// std::cout << line << '\n';
	}
	sort(begin(), end());
	std::cout << (*this)[1200].value;
}

bool operator<(const t_row& a, const t_row& b) {
	if (a.year == b.year) {
		if (a.month == b.month) {
			return (a.day < b.day);
		}
		return (a.month < b.month);
	}
	return (a.year < b.year);
}
