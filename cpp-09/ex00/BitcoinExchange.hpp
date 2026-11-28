/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:56:53 by egaziogl          #+#    #+#             */
/*   Updated: 2026/11/29 00:30:39 by egaziogl         ###   ########.fr       */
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

#include <vector>
#include <algorithm>
#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>

typedef struct s_row {
	int year;
	int month;
	int day;
	float value;
}	t_row;

class BitcoinExchange : public std::vector<t_row> {
	public:
		void parse(std::istream&);
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange&);
		~BitcoinExchange();
		BitcoinExchange& operator=(const BitcoinExchange&);
};

bool operator<(const t_row&, const t_row&);
// bool operator>(t_date, t_date);
// bool operator>=(t_date, t_date);
// bool operator<=(t_date, t_date);
// bool operator==(t_date, t_date);