#ifndef RPN_HPP
#define RPN_HPP

#include <stack>
#include <string>
#include <sstream>
#include <iostream>
#include <cstdlib>

class RPN {
private:
    std::stack<double> stack;
public:
    RPN();
    RPN(const RPN& other);
    RPN& operator=(const RPN& other);
    ~RPN();
    
    void evaluate(const std::string& expr);
};

#endif
