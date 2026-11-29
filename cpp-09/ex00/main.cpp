/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:56 by egaziogl          #+#    #+#             */
/*   Updated: 2026/11/29 19:22:26 by egaziogl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

void display_result(const BitcoinExchange& bce, const std::string& line) {
	(void) bce;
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
			<< "Error: Failed to open \"" << argv[1]
			<< "\"\n" << RST;
		return 1;
	}
	std::string line;
	while (std::getline(fs, line)) {
		display_result(bce, line);
	}

	return 0;
}
