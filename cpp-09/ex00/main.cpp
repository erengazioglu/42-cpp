/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:56 by egaziogl          #+#    #+#             */
/*   Updated: 2026/11/28 23:47:56 by egaziogl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

int main(int argc, char** argv) {
	if (argc != 2) {
		std::cerr << RED 
			<< "Usage: ./bitcoin <input-file>\n" << RST;
		return 1;
	}
	std::fstream fs(argv[1]);
	if (!fs.is_open()) {
		std::cerr << RED 
			<< "Error: Failed to open \"" << argv[1]
			<< "\"\n" << RST;
		return 1;
	}
	BitcoinExchange bce;
	bce.parse(fs);

	t_row a = {2024, 3, 5, 10};
	t_row b = {2023, 10, 12, 10};
	std::cout << (b < a);
	return 0;
}