/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:00:11 by egaziogl          #+#    #+#             */
/*   Updated: 2026/11/30 01:40:44 by egaziogl         ###   ########.fr       */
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
	std::istringstream iss(argv[1]);
	int acc;
	iss	>> acc;
	if (!iss)
		return err("Invalid input");
	if (acc < 0 || acc > 9)
		return err("Values can only be 0-9");
	std::cout << acc << "\n";
	t_operation op;
	std::queue<t_operation> queue;
	while (iss >> op.val) {
		if (op.val > 9 || op.val < 0)
			return err("Values can only be 0-9");
		if (!(iss >> op.op)) {
			return err("Lone value at the end of expression");
		}
		queue.push(op);
	}
	if (!iss.eof()) {
		return err("Invalid RPN expression");
	}

	// int acc = *argv[1] - '0';
	// if (acc < 0 || acc > 9)
	// 	return err("Invalid RPN expression");
	// std::queue<t_operation> queue;
	// const std::string valid_ops = "+-*/";
	// for (int i = 2; i < argc; i += 2) {
	// 	t_operation op = {*argv[i] - '0', *argv[i + 1]};
	// 	if (op.val < 0 || op.val > 9)
	// 		return err("Invalid RPN expression");
	// 	queue.push(op);
	// }
	// std::cout << acc << '\n';
	// while (!queue.empty()) {
	// 	t_operation op = queue.front();
	// 	switch (op.op) {
	// 		case '+':
	// 			acc += op.val;
	// 			break;
	// 		case '-':
	// 			acc -= op.val;
	// 			break;
	// 		case '*':
	// 			acc *= op.val;
	// 			break;
	// 		case '/':
	// 			if (op.val == 0)
	// 				return err("Division by zero");
	// 			acc /= op.val;
	// 			break;
	// 		default:
	// 			return err("Invalid operator " + op.op);
	// 	}
	// 	queue.pop();
	// }
	// std::cout << acc << '\n';
	
	return 0;
}