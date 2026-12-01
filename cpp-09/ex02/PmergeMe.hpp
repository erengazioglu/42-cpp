/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:16 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/01 17:47:58 by egaziogl         ###   ########.fr       */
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

// change the container type
#include <vector>
#include <deque>
#include <sstream>
#include <iostream>
#include <exception>

class PmergeMe {
	public:
		PmergeMe();
		PmergeMe(int argc, char** argv);
		PmergeMe(const PmergeMe&);
		~PmergeMe();
		PmergeMe& operator=(const PmergeMe&);
		void sortVector();
		void sortDeque();
		class BadIntegerException : public std::exception {
			const char* what() const throw();
		};
		class BadInputException : public std::exception {
			const char* what() const throw();
		};
		class EmptyInputException : public std::exception {
			const char* what() const throw();
		};
		std::string			_raw;		// make private later
	private:
		std::vector<int>	_vector;	// remove later
		std::deque<int>		_deque;		// remove later
};