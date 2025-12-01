#include<random>

double Ex_random()
{
	std::mt19937 Rnd(std::random_device{} ());
	std::uniform_real_distribution<double> u(-1,0);
	return -u(Rnd);
}