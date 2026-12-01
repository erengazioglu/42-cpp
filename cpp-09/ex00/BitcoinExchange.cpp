/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:56:35 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/01 13:51:00 by egaziogl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& src) 
	: std::map<t_date, double>(src) {
}

BitcoinExchange::~BitcoinExchange() {
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& src) {
	std::map<t_date, double>::operator=(src);
	return *this;
}

BitcoinExchange::const_iterator BitcoinExchange::closest(const t_date& date) const {
	BitcoinExchange::const_iterator it = upper_bound(date);
	if (it == begin()) {
		return end();
	}
	return --it;
}

void BitcoinExchange::parse(std::istream& s) {
	std::string line;
	t_date date;
	double value;
	std::getline(s, line);
	if (line != "date,exchange_rate") {
		throw std::exception(); // replace with member exception 'HeaderParseError'
	}
	while (std::getline(s, line)) {
		std::istringstream iss(line);
		char sep[3];
		iss	>> date.year		>> sep[0]
			>> date.month	>> sep[1]
			>> date.day		>> sep[2]
			>> value;
		if (!iss 
			|| date.year <= 1000
			|| date.month <= 0 || date.month > 12
			|| date.day <= 0 || date.day > 31
			|| sep[0] != '-' || sep[1] != '-'
			|| sep[2] != ','
		) {
			std::cerr << RED << "malformed db line: "
			<< line << '\n' << RST;
		}
		(*this)[date] = value;
	}
}

std::ostream& operator<<(std::ostream& os, const t_date& row) {
	os << row.year << '/'
		<< row.month << '/'
		<< row.day << '\n';
	return os;
}

bool operator<(const t_date& a, const t_date& b) {
	if (a.year == b.year) {
		if (a.month == b.month) {
			return (a.day < b.day);
		}
		return (a.month < b.month);
	}
	return (a.year < b.year);
}

bool operator==(const t_date& a, const t_date& b) {
	return (
		(a.year == b.year) && (a.month == b.month) && (a.day == b.day)
	);
}