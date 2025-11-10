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
    std::vector<size_t> order;
    std::vector<size_t> jacob(2, 1);
    jacob[0] = 0;
    while (jacob.back() < n)
        jacob.push_back(jacob[jacob.size() - 1] + 2 * jacob[jacob.size() - 2]);

    std::vector<bool> used(n + 1, false);
    for (size_t i = 2; i < jacob.size(); i++) {
        size_t start = jacob[i];
        size_t prev = jacob[i - 1];
        while (start > prev && start <= n) {
            if (!used[start]) {
                order.push_back(start);
                used[start] = true;
            }
            start--;
        }
    }
    for (size_t i = 1; i <= n; i++)
        if (!used[i])
            order.push_back(i);
    return order;
}

void PmergeMe::fordJohnsonVector(std::vector<int>& arr) {
    if (arr.size() <= 1)
        return;

    std::vector<int> larger, smaller;
    for (size_t i = 0; i < arr.size(); i += 2) {
        if (i + 1 < arr.size()) {
            int a = arr[i];
            int b = arr[i + 1];
            if (a > b)
                std::swap(a, b);
            smaller.push_back(a);
            larger.push_back(b);
        } else
            larger.push_back(arr[i]);
    }

    fordJohnsonVector(larger);
    std::vector<size_t> order = jacobsthalOrder(smaller.size());
    for (size_t i = 0; i < order.size(); i++) {
        size_t idx = order[i] - 1;
        if (idx < smaller.size()) {
            std::vector<int>::iterator pos =
                std::lower_bound(larger.begin(), larger.end(), smaller[idx]);
            larger.insert(pos, smaller[idx]);
        }
    }
    arr.swap(larger);
}

void PmergeMe::fordJohnsonDeque(std::deque<int>& arr) {
    if (arr.size() <= 1)
        return;

    std::deque<int> larger, smaller;
    for (size_t i = 0; i < arr.size(); i += 2) {
        if (i + 1 < arr.size()) {
            int a = arr[i];
            int b = arr[i + 1];
            if (a > b)
                std::swap(a, b);
            smaller.push_back(a);
            larger.push_back(b);
        } else
            larger.push_back(arr[i]);
    }

    fordJohnsonDeque(larger);
    std::vector<size_t> order = jacobsthalOrder(smaller.size());
    for (size_t i = 0; i < order.size(); i++) {
        size_t idx = order[i] - 1;
        if (idx < smaller.size()) {
            std::deque<int>::iterator pos =
                std::lower_bound(larger.begin(), larger.end(), smaller[idx]);
            larger.insert(pos, smaller[idx]);
        }
    }
    arr.swap(larger);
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
