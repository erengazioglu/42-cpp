/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 13:58:54 by egaziogl          #+#    #+#             */
/*   Updated: 2026/11/29 23:10:48 by egaziogl         ###   ########.fr       */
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

#include <queue>
#include <sstream>
#include <iostream>

typedef struct s_operation {
	int		val;
	char	op;
}	t_operation;

class RPN : public std::queue<int> {
	public:
		RPN();
		RPN(const RPN&);
		~RPN();
		RPN& operator=(const RPN&);
};