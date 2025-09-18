#include "own_vector.hpp"


template <typename T>
void swap(T& f, T& s) {
	T temp_f = f;
	f = s;
	s = temp_f;
}


template <typename T>
Vector<T>::Vector() :_arr(nullptr), _size(), _capacity() {}

template <typename T>
Vector<T>::Vector(const Vector<T>& other) : _arr(new T[other.capacity()]), _capacity(other.capacity()), _size(other.size()) {
	for (size_t i = 0; i < _size; i++) {
		_arr[i] = other[i];
	}
}


template <typename T>
T& Vector<T>::operator[](size_t index) {
	return _arr[index];
}


template <typename T>
Vector<T>::~Vector() {
	delete[] _arr;
	_arr = nullptr;
}

template <typename T>
Vector<T>& Vector<T>::operator=(Vector other) {

	swap(other);
	return *this;
}

template <typename T>
void Vector<T>::push_back(const T& value) {
	if (_capacity <= _size) {
		size_t new_capacity = (_capacity == 0) ? 1 : _capacity * 2;
		reserve(new_capacity);
	}
	//::swap(_arr[_size], value);
	_arr[_size] = value;
	_size++;
}


template <typename T>
void Vector<T>::pop_back() {
	if (_size > 0) {
		_size = _size - 1;
	}
}

template<typename T>
Vector<T>::const_iterator Vector<T>::beginc() const {
	return const_iterator(_arr);
}

template<typename T>
Vector<T>::iterator Vector<T>::begin() {
	return iterator(_arr);
}

template<typename T>
Vector<T>::const_iterator Vector<T>::end() const {
	return const_iterator(_arr + _size);
}

template<typename T>
Vector<T>::iterator Vector<T>::end() {
	return iterator(_arr + _size);
}

template<typename T>
size_t  Vector<T>::capacity() const {
	return _capacity;
}

template<typename T>
size_t  Vector<T>::size() const {
	return _size;
}

template<typename T>
const T& Vector<T>::operator[](size_t index) const {
	return _arr[index];
}

template<typename T>
void Vector<T>::reserve(size_t new_capacity) {
	if (new_capacity > _capacity) {
		T* new_arr = new T[new_capacity];

		for (size_t i = 0; i < _size; i++) {
			new_arr[i] = _arr[i];
		}

		delete[] _arr;

		_capacity = new_capacity;
		_arr = new_arr;
	}
}

template <typename T>
void Vector<T>::shrink_to_fit() {
	_capacity = _size;
}

template <typename T>
Vector<T>::iterator Vector<T>::insert(const_iterator pos, const T& value) {
	if (_capacity <= _size) {
		size_t new_capacity = (_capacity == 0) ? 1 : _capacity * 2;
		reserve(new_capacity);
	}

	size_t index = pos - begin();

	for (size_t i = _size; i > index;i--) {
		::swap(_arr[i], _arr[i - 1]);
		//_arr[i] = _arr[i - 1];
	}
	::swap(_arr[index], _arr[value]);
	//_arr[index] = value;
	_size++;

	return begin() + index;
}

template <typename T>
Vector<T>::iterator Vector<T>::erase(iterator pos) {

	size_t index = pos - begin();
	for (size_t i = index; i < _size - 1;i++) {
		_arr[i] = _arr[i + 1];
	}
	_size--;

	return begin() + index;
}


template <typename T>
void Vector<T>::clear() {
	delete[] _arr;
	_arr = nullptr;
	_size = 0;
}

template <typename T>
void Vector<T>::swap(Vector& other) {
	//Массив
	T* temp_arr = _arr;
	_arr = other._arr;
	other._arr = temp_arr;

	//capacity
	size_t temp_capacity = _capacity;
	_capacity = other._capacity;
	other._capacity = temp_capacity;

	//size
	size_t temp_size = _size;
	_size = other._size;
	other._size = temp_size;
}


///iterator

template<typename T>
MyIterator<T>::MyIterator() : _ptr(nullptr) {}

template<typename T>
MyIterator<T>::MyIterator(T* ptr) : _ptr(ptr) {}

template<typename T>
MyIterator<T>::MyIterator(const MyIterator& it) {
	_ptr = it._ptr;
}

template<typename T>
MyIterator<T>& MyIterator<T>::operator =(const MyIterator& other) {
	if (*this != other) {
		_ptr = other._ptr;
	}
	return *this;
}
template<typename T>
MyIterator<T>::~MyIterator() {
	_ptr = nullptr;
}

template<typename T>
bool MyIterator<T>::operator!=(const MyIterator& other) const {
	return _ptr != other._ptr;
}

template<typename T>
bool MyIterator<T>::operator==(const MyIterator& other) const {
	return _ptr == other._ptr;
}


template<typename T>
MyIterator<T> MyIterator<T>::operator+(const MyIterator& other) {
	size_t distance = other._ptr - _ptr;
	MyIterator temp(_ptr + distance);
	return temp;
}

template<typename T>
MyIterator<T> MyIterator<T>::operator+(const size_t distance) {
	MyIterator temp(_ptr + distance);
	return temp;
}

template<typename T>
size_t MyIterator<T>::operator-(const MyIterator& other) {
	size_t distance = other._ptr - _ptr;
	return distance;
}

template<typename T>
MyIterator<T> MyIterator<T>::operator-(const size_t distance) {
	MyIterator temp(_ptr - distance);
	return temp;
}




template<typename T>
MyIterator<T>& MyIterator<T>::operator ++() {
	++_ptr;
	return *this;
}

template<typename T>
MyIterator<T>  MyIterator<T>::operator ++(int) {
	MyIterator temp(*this);
	operator ++();
	return temp;
}

template<typename T>
MyIterator<T>& MyIterator<T>::operator --() {    // префиксный декремент
	--_ptr;
	return *this;
}
template<typename T>
MyIterator<T>  MyIterator<T>::operator --(int) { // постфиксный декремент
	MyIterator temp(*this);
	operator--();
	return temp;
}

template<typename T>
T& MyIterator<T>::operator*() {
	return *_ptr;
}

template<typename T>
const T& MyIterator<T>::operator *() const {
	return *_ptr;
}

template<typename T>
T* MyIterator<T>::operator ->() {
	return _ptr;
}

template<typename T>
const T* MyIterator<T>::operator ->() const {
	return _ptr;
}