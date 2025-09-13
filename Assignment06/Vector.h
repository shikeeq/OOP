#ifndef VECTOR_H
#define VECTOR_H
#include <iostream>
#include <stdexcept> // for std::out_of_range
template <class T>
class Vector {
public:
  Vector();                      // creates an empty vector
  Vector(int size);              // creates a vector for holding 'size' elements
  Vector(const Vector& r);       // the copy ctor
  ~Vector();                     // destructs the vector 
  T& operator[](int index);      // accesses the specified element without bounds checking
  T& at(int index);              // accesses the specified element, throws an exception of
                                 // type 'std::out_of_range' when index <0 or >=m_nSize
  int size() const;              // return the size of the container
  void push_back(const T& x);    // adds an element to the end 
  void clear();                  // clears the contents
  bool empty() const;            // checks whether the container is empty 
private:
  void inflate();                // expand the storage of the container to a new capacity,
                                 // e.g. 2*m_nCapacity
  T *m_pElements;                // pointer to the dynamically allocated storage
  int m_nSize;                   // the number of elements in the container
  int m_nCapacity;               // the total number of elements that can be held in the
                                 // allocated storage
};
template <class T>
Vector<T>::Vector() {
    m_pElements = nullptr;       // initialize pointer to nullptr
    m_nSize = 0;                 // set size to 0
    m_nCapacity = 0;             // set capacity to 0
};

template <class T>
Vector<T>::Vector(int size) {
    m_pElements = new T[size];   // dynamically allocate memory for 'size' elements
    m_nSize = size;              // set the size to the specified size
    m_nCapacity = size;          // set the capacity to the specified size
};

template <class T>
Vector<T>::Vector(const Vector& r) {
    m_pElements = new T[r.m_nSize];  // allocate memory for the size of the other vector
    m_nSize = r.m_nSize;             // copy the size
    m_nCapacity = r.m_nCapacity;     // copy the capacity
    for(int i = 0; i < m_nSize; i++) {
        m_pElements[i] = r.m_pElements[i];  // copy each element from the other vector
    }
};

template <class T>
Vector<T>::~Vector() {
    delete[] m_pElements;    // deallocate the memory when the vector is destroyed
};

template <class T>
T& Vector<T>::operator[](int index) {
    return m_pElements[index];    // return the element at the given index without bounds checking
};

template <class T>
T& Vector<T>::at(int index) {
    if (index < 0 || index >= m_nSize) {
        throw std::out_of_range("Index out of range");  // throw an exception if the index is out of range
    }
    return m_pElements[index];    // return the element at the given index
};

template <class T>
int Vector<T>::size() const {
    return m_nSize;    // return the current number of elements in the vector
};

template <class T>
void Vector<T>::push_back(const T& x) {
    if (m_nSize == m_nCapacity) {
        inflate();    // increase capacity if needed
    }
    m_pElements[m_nSize] = x;  // insert the new element at the end
    m_nSize++;                  // increase the size
};

template <class T>
void Vector<T>::clear() {
    delete[] m_pElements;       // deallocate memory
    m_pElements = nullptr;      // reset the pointer to nullptr
    m_nSize = 0;                // reset the size to 0
    m_nCapacity = 0;            // reset the capacity to 0
};

template <class T>
bool Vector<T>::empty() const {
    return m_nSize == 0;         // return true if the vector is empty (size is 0)
};

template <class T>
void Vector<T>::inflate() {
    m_nCapacity = (m_nCapacity == 0) ? 1 : 2 * m_nCapacity;  // double the capacity, or set it to 1 if it was 0
    T* newElements = new T[m_nCapacity];  // allocate new memory for the expanded vector
    for (int i = 0; i < m_nSize; i++) {
        newElements[i] = m_pElements[i];  // copy existing elements to the new array
    }
    delete[] m_pElements;    // deallocate the old array
    m_pElements = newElements;  // set the pointer to the new array
};

#endif