#ifndef OWN_VECTOR_HPP
#define OWN_VECTOR_HPP


template <typename T>
class MyIterator {
public:
	MyIterator();
	MyIterator(T* ptr);
	MyIterator(const MyIterator& it);
	MyIterator& operator =(const MyIterator& other);

	~MyIterator();

	bool operator!=(const MyIterator& other) const;
	bool operator==(const MyIterator& other) const;

	MyIterator operator+(const MyIterator& other);
	MyIterator operator+(const size_t distance);
	size_t operator-(const MyIterator& other);
	MyIterator operator-(const size_t distance);

	MyIterator& operator ++();    // префиксный инкремент
	MyIterator  operator ++(int); // постфиксная инкремент
	MyIterator& operator --();    // префиксный декремент
	MyIterator  operator --(int); // постфиксный декремент

	// операторы обращения    
	T& operator *();
	const T& operator *() const;
	T* operator ->();
	const T* operator ->() const;
private:
	T* _ptr;
};


template<typename T>
class Vector {
private:
	size_t _size;
	size_t _capacity;
	T* _arr;
public:


	// +------------------------------------+
	// | ВСПОМОГАТЕЛЬНЫЕ ЧЛЕНЫ КЛАССА       |
	// | (конструкторы, деструктор и т. п.) |
	// +------------------------------------+

	// TODO
	// using const_iterator = ???;
	// using iterator = ???; 

	using iterator = MyIterator<T>;
	using const_iterator = MyIterator<const T>;

	Vector();
	Vector(const Vector<T>& other);

	~Vector();

	Vector& operator=(Vector other);

	// +--------------------+
	// | КОНСТАНТНЫЕ МЕТОДЫ |
	// +--------------------+

	const_iterator begin() const;
	const_iterator end() const;

	size_t size() const;
	size_t capacity() const;

	const T& operator[](size_t index) const;

	// +----------------------+
	// | НЕКОНСТАНТНЫЕ МЕТОДЫ |
	// +----------------------+

	iterator begin();
	iterator end();

	T& operator[](size_t index);

	void reserve(size_t new_capacity);
	void shrink_to_fit();

	iterator insert(const_iterator pos, const T& value);
	iterator erase(iterator pos);

	void push_back(const T& value);
	void pop_back();

	void clear();

	void swap(Vector& other);
};

//#include "own_vector.tpp"

#endif


////////



