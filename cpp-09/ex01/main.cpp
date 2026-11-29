/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:00:11 by egaziogl          #+#    #+#             */
/*   Updated: 2026/11/29 23:24:37 by egaziogl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"


int main(int argc, char** argv) {
	if (argc < 2) {
		std::cerr << RED 
			<< "Usage: ./RPN <expression>\n" << RST;
		return 1;
	}
	if (argc % 2) {
		std::cerr << RED 
			<< "Error: Invalid RPN expression.\n" << RST;
		return 1;
	}
	int acc = *argv[1] - '0';
	if (acc < 0 || acc > 9) {
		std::cerr << RED
			<< "Error: Invalid RPN expression.\n" << RST;
		return 1;
	}
	std::queue<t_operation> queue;
	const std::string valid_ops = "+-*/";
	for (int i = 2; i < argc; i += 2) {
		t_operation op = {*argv[i] - '0', *argv[i + 1]};
		if (op.val < 0 || op.val > 9
		) {
			std::cerr << RED
			<< "Error: Invalid RPN expression.\n" << RST;
			return 1;
		}
		queue.push(op);
	}
	std::cout << acc << '\n';
	while (!queue.empty()) {
		t_operation op = queue.front();
		switch (op.op) {
			case '+':
				acc += op.val;
				break;
			case '-':
				acc -= op.val;
				break;
			case '*':
				acc *= op.val;
				break;
			case '/':
				if (op.val == 0) {
					std::cerr << RED
						<< "Error: Division by zero.\n" << RST;
					return 1;
				}
				acc /= op.val;
				break;
			default:
				std::cerr << RED
					<< "Error: Invalid operator '" << op.op << "'.\n" << RST;
				return 1;
		}
		queue.pop();
	}
	std::cout << acc << '\n';
	
	return 0;
}