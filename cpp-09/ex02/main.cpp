/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egaziogl <egaziogl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:00:41 by egaziogl          #+#    #+#             */
/*   Updated: 2026/12/03 15:52:52 by egaziogl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"

int err(std::string msg) {
	std::cerr << RED << "Error: " << msg << ".\n" << RST;
	return 1;
}


int main(int argc, char** argv) {
	if (argc < 2)
		return err("usage: ./PmergeMe <positive numbers>");
	PmergeMe	pmm(argc, argv);
	// std::cout << pmm._raw << '\n';
	// try {
	// 	pmm.sortVector();
	// 	// pmm.sortList();
	// } catch (const std::exception& e) {
	// 	return err(e.what());
	// }
	return 0;
}