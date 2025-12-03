#include <stdexcept>
#include <iostream>
#include <string>

class IntVector {
private:
    int* elements;
    std::size_t count;

    bool checkValue(int val) const {
        return val >= -100 && val <= 100;
    }

    bool checkPosition(std::size_t pos) const {
        return pos < count;
    }

public:
    IntVector(std::size_t numElements) : count(numElements) {
        elements = new int[count];
        for (std::size_t i = 0; i < count; ++i) {
            elements[i] = 0;
        }
    }

    ~IntVector() {
        delete[] elements;
    }

    IntVector(const IntVector& source) : count(source.count) {
        elements = new int[count];
        for (std::size_t i = 0; i < count; ++i) {
            if (!checkValue(source.elements[i])) {
                delete[] elements;
                throw std::invalid_argument("Value " + std::to_string(source.elements[i]) + 
                                          " exceeds allowed range [-100, 100]");
            }
            elements[i] = source.elements[i];
        }
    }

    IntVector& operator=(const IntVector& source) {
        if (this != &source) {
            for (std::size_t i = 0; i < source.count; ++i) {
                if (!checkValue(source.elements[i])) {
                    throw std::invalid_argument("Value " + std::to_string(source.elements[i]) + 
                                              " exceeds allowed range [-100, 100]");
                }
            }
            
            delete[] elements;
            count = source.count;
            elements = new int[count];
            for (std::size_t i = 0; i < count; ++i) {
                elements[i] = source.elements[i];
            }
        }
        return *this;
    }

    int& operator[](std::size_t pos) {
        if (!checkPosition(pos)) {
            throw std::out_of_range("Position " + std::to_string(pos) + 
                                  " invalid for vector with " + 
                                  std::to_string(count) + " elements");
        }
        return elements[pos];
    }

    const int& operator[](std::size_t pos) const {
        if (!checkPosition(pos)) {
            throw std::out_of_range("Position " + std::to_string(pos) + 
                                  " invalid for vector with " + 
                                  std::to_string(count) + " elements");
        }
        return elements[pos];
    }

    void assign(std::size_t pos, int val) {
        if (!checkPosition(pos)) {
            throw std::out_of_range("Position " + std::to_string(pos) + 
                                  " invalid for vector with " + 
                                  std::to_string(count) + " elements");
        }
        if (!checkValue(val)) {
            throw std::invalid_argument("Value " + std::to_string(val) + 
                                      " exceeds allowed range [-100, 100]");
        }
        elements[pos] = val;
    }

    int retrieve(std::size_t pos) const {
        if (!checkPosition(pos)) {
            throw std::out_of_range("Position " + std::to_string(pos) + 
                                  " invalid for vector with " + 
                                  std::to_string(count) + " elements");
        }
        return elements[pos];
    }

    std::size_t length() const {
        return count;
    }

    void display() const {
        std::cout << "{";
        for (std::size_t i = 0; i < count; ++i) {
            std::cout << elements[i];
            if (i < count - 1) {
                std::cout << ", ";
            }
        }
        std::cout << "}" << std::endl;
    }

    void append(int val) {
        if (!checkValue(val)) {
            throw std::invalid_argument("Value " + std::to_string(val) + 
                                      " exceeds allowed range [-100, 100]");
        }
        
        int* newElements = new int[count + 1];
        for (std::size_t i = 0; i < count; ++i) {
            newElements[i] = elements[i];
        }
        newElements[count] = val;
        
        delete[] elements;
        elements = newElements;
        count += 1;
    }

    IntVector combine(const IntVector& other) const {
        std::size_t maxLength = (count > other.count) ? count : other.count;
        IntVector result(maxLength);
        
        for (std::size_t i = 0; i < maxLength; ++i) {
            int first = (i < count) ? elements[i] : 0;
            int second = (i < other.count) ? other.elements[i] : 0;
            result.elements[i] = first + second;
        }
        
        return result;
    }

    IntVector difference(const IntVector& other) const {
        std::size_t maxLength = (count > other.count) ? count : other.count;
        IntVector result(maxLength);
        
        for (std::size_t i = 0; i < maxLength; ++i) {
            int first = (i < count) ? elements[i] : 0;
            int second = (i < other.count) ? other.elements[i] : 0;
            result.elements[i] = first - second;
        }
        
        return result;
    }
};

int main() {
    try {
        IntVector first(3);
        
        first.assign(0, 10);
        first.assign(1, -50);
        first.assign(2, 100);
        
        std::cout << "First vector: ";
        first.display();
        
        IntVector second(2);
        second.assign(0, 5);
        second.assign(1, 15);
        
        std::cout << "Second vector: ";
        second.display();
        
        IntVector combined = first.combine(second);
        std::cout << "Combined vectors: ";
        combined.display();
        
        IntVector subtracted = first.difference(second);
        std::cout << "Subtracted vectors: ";
        subtracted.display();
        
        first.append(40);
        std::cout << "First vector after appending 40: ";
        first.display();
        
        std::cout << "\nTesting error handling:\n";
        
        try {
            first.assign(10, 50);
        } catch (const std::out_of_range& e) {
            std::cout << "Range violation: " << e.what() << std::endl;
        }
        
        try {
            first.assign(0, 150);
        } catch (const std::invalid_argument& e) {
            std::cout << "Argument error: " << e.what() << std::endl;
        }
        
        try {
            int value = first[10];
        } catch (const std::out_of_range& e) {
            std::cout << "Range violation (operator[]): " << e.what() << std::endl;
        }
        
        try {
            first.append(-150);
        } catch (const std::invalid_argument& e) {
            std::cout << "Argument error (append): " << e.what() << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cout << "Unexpected error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}