/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:56 by egaziogl          #+#    #+#             */
/*   Updated: 2026/11/29 19:56:02 by egaziogl         ###   ########.fr       */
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
	(void) bce;
	std::istringstream iss(line);
	char	sep[3];
	t_row	input;
	iss	>> input.year	>> sep[0]
		>> input.month	>> sep[1]
		>> input.day	>> sep[2]
		>> input.value;
	if (!iss
		|| input.year <= 1000
		|| input.month <= 0 || input.month > 12
		|| input.day <= 0 || input.day > 31
		|| sep[0] != '-' || sep[1] != '-'
		|| sep[2] != '|'
	) {
		display_error("invalid input", line);
		return ;
	}
	if (input.value < 0 || input.value > 1000) {
		display_error("value must be between 0-1000", line);
		return ;
	}
	std::cout << line << '\n';
}

int main(int argc, char** argv) {
	if (argc != 2) {
		std::cerr << RED 
			<< "Usage: ./bitcoin <input-file>\n" << RST;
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
	}
	while (std::getline(fs, line)) {
		display_result(bce, line);
	}

	return 0;
}
