/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:56:53 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/01 13:11:31 by egaziogl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#define RED "\033[31m"
#define GRN "\033[32m"
#define YEL "\033[33m"
#define BLU "\033[34m"
#define MAG "\033[35m"
#define CYN "\033[36m"
#define RST "\033[0m"

#include <map>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>

typedef struct s_date {
	int year;
	int month;
	int day;
}	t_date;

class BitcoinExchange : public std::map<t_date, double> {
	public:
		void parse(std::istream&);
		const_iterator closest(const t_date&) const;
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange&);
		~BitcoinExchange();
		BitcoinExchange& operator=(const BitcoinExchange&);
};

std::ostream& operator<<(std::ostream&, const t_date&);
bool operator<(const t_date&, const t_date&);
bool operator==(const t_date&, const t_date&);
// bool operator>(t_date, t_date);
// bool operator>=(t_date, t_date);
// bool operator<=(t_date, t_date);