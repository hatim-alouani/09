#include "BitcoinExchange.hpp"
void f(){system("leaks btc");}
int main(int ac, char **av) {atexit(f);
	if (ac != 2) { 
        std::cerr << "Error: could not open file." << std::endl; 
        return 1; 
    }

	BitcoinExchange btc;
	btc.loadDatabase("data.csv");
	btc.processInput(av[1]);
    
	return 0;
}
