#include "RPN.hpp"

RPN::RPN() { }

RPN::RPN(const RPN& other) {
    *this = other;
}

RPN& RPN::operator=(const RPN& other) { 
    if (this != &other)
        stack = other.stack;
    return *this; 
}

RPN::~RPN() { }

void RPN::evaluate(const std::string& str) {
    std::string token;

    for (size_t i = 0; i < str.size(); ++i) {
        char c = str[i];

        if (c == ' ')
            continue;

        if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (stack.size() < 2) {
                std::cerr << "Error" << std::endl;
                return;
            }

            double b = stack.top(); 
            stack.pop();
            double a = stack.top(); 
            stack.pop();

            if (c == '+')
                stack.push(a + b);
            else if (c == '-')
                stack.push(a - b);
            else if (c == '*')
                stack.push(a * b);
            else if (c == '/') {
                if (b == 0) {
                    std::cerr << "Error" << std::endl;
                    return;
                }
                stack.push(a / b);
            }
        }
        else if (isdigit(c)) {
            stack.push(c - '0');
        }
        else {
            std::cerr << "Error" << std::endl;
            return;
        }
    }

    if (stack.size() != 1)
        std::cerr << "Error" << std::endl;
    else
        std::cout << stack.top() << std::endl;
}

