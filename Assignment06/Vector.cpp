#include "Vector.h"

// Main function to test the Vector class
int main() {
    Vector<int> vec;
    // Test empty
    std::cout << "Is vector empty? " << (vec.empty() ? "Yes" : "No") << std::endl;
    std::cout << "Size of vector: " << vec.size() << std::endl;

    // Test push_back
    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);

    // Test size
    std::cout << "Size of vector: " << vec.size() << std::endl;

    // Test operator[]
    std::cout << "First element: " << vec[0] << std::endl;
    std::cout << "Second element: " << vec[1] << std::endl;
    std::cout << "Third element: " << vec[2] << std::endl;

    // Test at() with bounds checking
    try {
        std::cout << "Element at index 1: " << vec.at(1) << std::endl;
        std::cout << "Element at index 3: " << vec.at(3) << std::endl; // Should throw exception
    } catch (const std::out_of_range& e) {
        std::cout << "Exception caught: " << e.what() << std::endl;
    }

    // Test clear
    vec.clear();
    std::cout << "Size after clearing: " << vec.size() << std::endl;

    // Test empty()
    std::cout << "Is vector empty? " << (vec.empty() ? "Yes" : "No") << std::endl;

    // Test pushing elements after clear
    vec.push_back(40);
    vec.push_back(50);
    std::cout << "Size after pushing new elements: " << vec.size() << std::endl;
    std::cout << "First element: " << vec[0] << std::endl;
    std::cout << "Second element: " << vec[1] << std::endl;

    // Test copy constructor
    Vector<int> vecCopy = vec;
    std::cout << "Size of copied vector: " << vecCopy.size() << std::endl;
    std::cout << "First element of copied vector: " << vecCopy[0] << std::endl;

    return 0;
}
