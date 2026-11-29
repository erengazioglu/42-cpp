/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:56:35 by egaziogl          #+#    #+#             */
/*   Updated: 2026/11/29 20:09:09 by egaziogl         ###   ########.fr       */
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

t_row BitcoinExchange::closest_row(const t_row& date) const {
	BitcoinExchange::const_iterator it = std::upper_bound(
		begin(), end(), date
	) - 1;
	return	*it;
}

void BitcoinExchange::parse(std::istream& s) {
	std::string line;
	t_row row;
	std::getline(s, line);
	if (line != "date,exchange_rate") {
		throw std::exception(); // replace with member exception 'HeaderParseError'
	}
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
			std::cerr << RED << "malformed db line: "
			<< line << '\n' << RST;
		}
		this->push_back(row);
		// std::cout << line << '\n';
	}
	sort(begin(), end());
}

std::ostream& operator<<(std::ostream& os, const t_row& row) {
	os << row.year << '/'
		<< row.month << '/'
		<< row.day << ": "
		<< row.value << '\n';
	return os;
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

