/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:35 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/01 15:47:29 by egaziogl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"

RPN::RPN() {}

RPN::~RPN() {}

RPN::RPN(const RPN& src) : 
	std::stack<int, std::list<int> >(src)
{}

RPN& RPN::operator=(const RPN& src)
{
	if (&src != this)
		std::stack<int, std::list<int> >::operator=(src);
	return *this;
}

void RPN::perform(char op) {
	if (size() < 2)
		throw OperandException();
	int a = top();
	pop();
	switch (op) {
		case '+':
			top() += a;
			break;
		case '-':
			top() -= a;
			break;
		case '*':
			top() *= a;
			break;
		case '/':
			if (a == 0)
				throw ZeroDivisionException();
			top() /= a;
			break;
		default:
			throw InvalidOperatorException();
	}
}

const char* RPN::OperandException::what() const throw() {
	return "Too many operators (not enough operands)";
}
const char* RPN::ZeroDivisionException::what() const throw() {
	return "Division by zero";
}
const char* RPN::InvalidOperatorException::what() const throw() {
	return "Invalid operator";
}