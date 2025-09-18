#include "own_vector.hpp"
#include <iostream>
template <typename T>
void swap(T& f, T& s) {
	T temp_f = f;
	f = s;
	s = temp_f;
}

int main() {
	int a = 5;
	int b = 10;
	std::cout << a << "- a; b - " << b << '\n';
	swap(a, b);
	std::cout << a << "- a; b - " << b;
	
	std::ios_base::sync_with_ios_Base
	//Vector<int> vec;
	//vec.push_back(5);
	//vec.push_back(4);
	//vec.push_back(3);
	//vec.push_back(2);
	//vec.push_back(1);
	//vec.push_back(0);
	//std::cout << vec[0] << '\n';
	///*for (int el : vec) {
	//	std::cout << el;
	//}*/

	//std::cout << vec.capacity() << "  " << vec.size() << '\n';

	//vec.reserve(12.5);

	//std::cout << vec.capacity() << "  " << vec.size() << '\n';

	return 0;
}