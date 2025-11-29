#include "helper.h"


int createRandomInt(int lowLimit, int highLimit) {
	std::random_device rd;
	std::mt19937 mt(rd());
	std::uniform_int_distribution<int> dist(lowLimit, highLimit);

	return dist(mt);

}