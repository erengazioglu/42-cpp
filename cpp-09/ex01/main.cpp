/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:00:11 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/01 15:51:38 by egaziogl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

int err(std::string msg) {
	std::cerr << RED << "Error: " << msg << ".\n" << RST;
	return 1;
}

int main(int argc, char** argv) {
	if (argc != 2 || !*argv[1])
		return err("usage: ./RPN <expression>");
	std::istringstream	iss(argv[1]);
	RPN					rpn;
	std::string			next;
	while (iss >> next) {
		if (next.size() != 1)
			return err("Invalid input (multiple characters without whitespace)");
		if (next[0] >= '0' && next[0] <= '9')
			rpn.push(next[0] - '0');
		else {
			try {
				rpn.perform(next[0]);
			} catch (const std::exception& e) {
				return err(e.what());
			}
		}
	}
	if (rpn.size() == 0)
		return err("Invalid/empty input");
	if (rpn.size() > 1)
		return err("Too many operands (not enough operators)");	
	std::cout << GRN << "Result: " << rpn.top() << RST << "\n";
	return 0;
}
