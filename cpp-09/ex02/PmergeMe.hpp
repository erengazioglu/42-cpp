/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:59:16 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/05 18:28:19 by egaziogl         ###   ########.fr       */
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
#include <algorithm>

typedef struct s_num {
	int 				value;
	std::vector<int>	idx;
}	t_num;

typedef std::vector<t_num*>	t_vect;
typedef	std::list<t_num*>	t_list;

typedef std::vector<t_num*>::iterator	t_vect_iter;
typedef	std::list<t_num*>::iterator		t_list_iter;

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
		t_vect	_fordJohnson(t_vect& input);
		t_list	_fordJohnson(t_list& input);
		static unsigned int	_jacobsthal(size_t);
		void				_jacobsthal_merge(t_vect& losers, t_vect& winners, t_vect& chain);
};

std::ostream& operator<<(std::ostream&, const t_num&);
bool operator<(t_num, t_num);
bool operator>=(t_num, t_num);
bool less_by_value(t_num* a, t_num* b);

template <typename T>
std::ostream& operator<<(std::ostream& os, std::vector<T> src) {
	for (typename std::vector<T>::const_iterator it = src.begin(); it < src.end(); it++)
		os << *it << ' ';
	return os;
};
