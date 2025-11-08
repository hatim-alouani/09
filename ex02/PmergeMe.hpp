#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <iostream>
#include <vector>
#include <deque>
#include <string>
#include <climits>
#include <cstdlib>
#include <ctime>
#include <cctype>

class PmergeMe {
    std::vector<int> v;
    std::deque<int>  d;

    public:
        PmergeMe();
        PmergeMe(int ac, char **av);
        PmergeMe(const PmergeMe& other);
        PmergeMe& operator=(const PmergeMe& other);
        ~PmergeMe();

        void fordJohnsonVector(std::vector<int>&);
        void fordJohnsonDeque(std::deque<int>&);
        std::vector<size_t> jacobsthalOrder(size_t n);
        void display();
};

#endif
