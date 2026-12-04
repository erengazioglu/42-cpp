/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:16 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/03 23:59:43 by egaziogl         ###   ########.fr       */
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
#include <list>
#include <sstream>
#include <iostream>
#include <exception>

typedef struct s_item {
	int	idx;
	int	val;
}	t_item;

typedef struct s_pair {
	t_item winner;
	t_item loser;
}	t_pair;

typedef struct s_item2 {
	std::vector<int>	idx;
	int 				value;
} t_item2;

typedef std::list<t_item>::const_iterator t_lit;
typedef std::vector<t_item>::const_iterator t_vit;

class PmergeMe {
	public:
		PmergeMe();
		PmergeMe(int argc, char** argv);
		PmergeMe(const PmergeMe&);
		~PmergeMe();
		PmergeMe& operator=(const PmergeMe&);
		void sortVector();
		void sortList();
		class BadIntegerException : public std::exception {
			const char* what() const throw();
		};
		class BadInputException : public std::exception {
			const char* what() const throw();
		};
		class EmptyInputException : public std::exception {
			const char* what() const throw();
		};
	private:
		std::string			_raw;		// make private later
		std::vector<t_item2>	_fordJohnson(std::vector<t_item2>& input);
		std::list<t_item2>	_fordJohnson(std::list<t_item2>& input);
		static unsigned int	_jacobsthal(size_t);
};

std::ostream& operator<<(std::ostream&, const t_item&);
std::ostream& operator<<(std::ostream&, const t_pair&);

template <typename T>
std::ostream& operator<<(std::ostream& os, std::vector<T> src) {
	for (typename std::vector<T>::const_iterator it = src.begin(); it < src.end(); it++)
		os << *it << ' ';
	return os;
};
