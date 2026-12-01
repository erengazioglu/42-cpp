/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:56 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/01 13:53:31 by egaziogl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

void display_error(const std::string& err, const std::string& line) {
	std::cerr << YEL
		<< "Error: " << err
		<< " (" << line << ")\n"
		<< RST;
}

void display_result(const BitcoinExchange& bce, const std::string& line) {
	std::istringstream iss(line);
	char	sep[3];
	t_date	date;
	double	value;
	iss	>> date.year	>> sep[0]
		>> date.month	>> sep[1]
		>> date.day	>> sep[2]
		>> value;
	if (!iss
		|| date.year <= 1000
		|| date.month <= 0 || date.month > 12
		|| date.day <= 0 || date.day > 31
		|| sep[0] != '-' || sep[1] != '-'
		|| sep[2] != '|'
	) {
		display_error("invalid input", line);
		return ;
	}
	if (value < 0 || value >= 1000) {
		display_error("value must be between 0-1000", line);
		return ;
	}
	BitcoinExchange::const_iterator	row = bce.closest(date);
	if (row == bce.end()) {
		display_error("no data available for this date", line);
		return ;
	}
	std::cout << std::setfill('0') << std::setprecision(3) << std::fixed
		<< date.year << '-' 
		<< std::setw(2) << date.month << '-'
		<< std::setw(2) << date.day
		<< std::setfill(' ') << ": "
		<< std::setw(8) << value
		<< " * " << std::setw(12) << row->second
		<< " = " << std::setw(16) << row->second * value
		<< '\n';
}

int main(int argc, char** argv) {
	if (argc != 2) {
		std::cerr << RED 
			<< "Usage: ./btc <input-file>\n" << RST;
		return 1;
	}
	std::fstream fs("data.csv");
	if (!fs.is_open()) {
		std::cerr << RED 
			<< "Error: Failed to open \"data.csv\" file.\n"
			<< RST;
		return 1;
	}
	BitcoinExchange bce;
	bce.parse(fs);
	fs.close();
	fs.clear();
	
	fs.open(argv[1]);
	if (!fs.is_open()) {
		std::cerr << RED 
			<< "Error: Failed to open file \"" << argv[1]
			<< "\".\n" << RST;
		return 1;
	}
	std::string line;
	std::getline(fs, line);
	if (line != "date | value") {
		std::cerr << RED
		<< "Error: Malformed header in file \"" << argv[1]
		<< "\".\n" << RST;
		return 1;
	}
	while (std::getline(fs, line)) {
		display_result(bce, line);
	}

	return 0;
}
