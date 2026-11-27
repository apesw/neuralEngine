/* 
    This file is a test file that isn't compiled and serves as an example how some tests could be run
    There is also a dedicated tests folder in the root of a library, where libraries tests are better run from. 
	A specific library tests should be written there.

	Example in ./libraries/core/test/
    
*/

#include <iostream>
#include <cassert>
#include <random>

int main()  {
	std::cout << "Welcome to terminal testing part." << std::endl;
	std::cout << "Running tests..." << std::endl;
	std::mt19937 rng(std::random_device{}());
	std::uniform_int_distribution<int> dist(0, 1);

	int value = dist(rng);

	if(value == 0) {
		std::cout << "Random is zero." << std::endl;
		assert(value == 0);
	}
	else {
		std::cout << "Random is" << value <<std::endl;
		std::cout << "Random is one." << std::endl;
		assert(value == 1);
	}
	return 0;
}
