/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:58:54 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/01 15:46:04 by egaziogl         ###   ########.fr       */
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

#include <stack>
#include <list>
#include <sstream>
#include <iostream>
#include <exception>

class RPN : public std::stack<int, std::list<int> > {
	public:
		RPN();
		RPN(const RPN&);
		~RPN();
		RPN& operator=(const RPN&);
		void perform(char);
		class OperandException : public std::exception {
			const char* what() const throw();
		};
		class ZeroDivisionException : public std::exception {
			const char* what() const throw();
		};
		class InvalidOperatorException : public std::exception {
			const char* what() const throw();
		};
};