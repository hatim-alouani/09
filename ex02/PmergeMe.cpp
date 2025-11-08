#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe& other) { *this = other; }

PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
    if (this != &other) {
        v = other.v;
        d = other.d;
    }
    return *this;
}

PmergeMe::~PmergeMe() {}

PmergeMe::PmergeMe(int ac, char **av) {
    for (int i = 1; i < ac; i++) {
        std::string s(av[i]);
        if (s.empty()) {
            std::cerr << "Error" << std::endl;
            std::exit(1);
        }
        for (size_t j = 0; j < s.size(); j++)
            if (!std::isdigit(static_cast<unsigned char>(s[j]))) {
                std::cerr << "Error" << std::endl;;
                std::exit(1);
            }
        long n = std::atol(s.c_str());
        if (n < 0 || n > INT_MAX) {
            std::cerr << "Error" << std::endl;
            std::exit(1);
        }
        v.push_back(static_cast<int>(n));
        d.push_back(static_cast<int>(n));
    }
}

std::vector<size_t> PmergeMe::jacobsthalOrder(size_t n) {
    std::vector<size_t> jacob;
    jacob.push_back(0);
    jacob.push_back(1);
    while (jacob.back() < n)
        jacob.push_back(jacob[jacob.size() - 1] + 2 * jacob[jacob.size() - 2]);
    return jacob;
}


void PmergeMe::fordJohnsonVector(std::vector<int>& arr) {
    
}


void PmergeMe::fordJohnsonDeque(std::deque<int>& arr) {
   
}

void PmergeMe::display() {
    std::cout << "Before: ";
    for (size_t i = 0; i < v.size(); i++)
        std::cout << v[i] << " ";
    std::cout << std::endl;

    clock_t start = std::clock();
    fordJohnsonVector(v);
    clock_t end = std::clock();
    double vtime = double(end - start) / CLOCKS_PER_SEC * 1e6;

    start = std::clock();
    fordJohnsonDeque(d);
    end = std::clock();
    double dtime = double(end - start) / CLOCKS_PER_SEC * 1e6;

    std::cout << "After: ";
    for (size_t i = 0; i < v.size(); i++)
        std::cout << v[i] << " ";
    std::cout << std::endl;

    std::cout << "Time to process a range of " << v.size()
              << " elements with std::vector : " << vtime << " us\n";
    std::cout << "Time to process a range of " << d.size()
              << " elements with std::deque  : " << dtime << " us\n";
}
