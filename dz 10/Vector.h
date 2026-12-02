#pragma once
#include <iostream>
#include <string>
#include <stdexcept>

template <typename T>
class Vector;

template <typename T>
Vector<T> operator+(const Vector<T>& lhs, const Vector<T>& rhs);

template <typename T>
Vector<T> operator-(const Vector<T>& lhs, const Vector<T>& rhs);

template <typename T>
T operator*(const Vector<T>& lhs, const Vector<T>& rhs);

template <typename T>
std::ostream& operator<<(std::ostream& os, const Vector<T>& vector);

template <typename T>
std::istream& operator>>(std::istream& is, Vector<T>& vector);

template <typename T>
class Vector
{
private:
    T* data;
    int size;
    int capacity;

public:
    Vector() : data(nullptr), size(0), capacity(0) {}

    explicit Vector(int initialSize) : size(initialSize), capacity(initialSize) {
        data = (capacity > 0) ? new T[capacity]() : nullptr;
    }

    Vector(const Vector& other) : size(other.size), capacity(other.capacity) {
        if (capacity > 0) {
            data = new T[capacity];
            for (int i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
        else {
            data = nullptr;
        }
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            capacity = other.capacity;
            if (capacity > 0) {
                data = new T[capacity];
                for (int i = 0; i < size; ++i) {
                    data[i] = other.data[i];
                }
            }
            else {
                data = nullptr;
            }
        }
        return *this;
    }

    ~Vector() {
        delete[] data;
    }

    int getSize() const {
        return size;
    }

    void pushBack(const T& element) {
        if (size >= capacity) {
            int newCapacity = (capacity == 0) ? 1 : capacity * 2;
            resize(newCapacity);
        }
        data[size++] = element;
    }

    void resize(int newCapacity) {
        if (newCapacity > capacity) {
            T* newData = new T[newCapacity];
            for (int i = 0; i < size; ++i) {
                newData[i] = data[i];
            }
            delete[] data;
            data = newData;
            capacity = newCapacity;
        }
    }

    T& operator[](int index) {
        return data[index];
    }

    const T& operator[](int index) const {
        return data[index];
    }

    friend Vector<T> operator+ <>(const Vector<T>& lhs, const Vector<T>& rhs);
    friend Vector<T> operator- <>(const Vector<T>& lhs, const Vector<T>& rhs);
    friend T operator* <>(const Vector<T>& lhs, const Vector<T>& rhs);
    friend std::ostream& operator<< <>(std::ostream& os, const Vector<T>& vector);
    friend std::istream& operator>> <>(std::istream& is, Vector<T>& vector);
};

template <typename T>
Vector<T> operator+(const Vector<T>& lhs, const Vector<T>& rhs) {
    if (lhs.size != rhs.size) {
        throw std::invalid_argument("Размеры векторов должны совпадать для сложения!");
    }
    Vector<T> result(lhs.size);
    for (int i = 0; i < lhs.size; ++i) {
        result[i] = lhs.data[i] + rhs.data[i];
    }
    return result;
}

template <typename T>
Vector<T> operator-(const Vector<T>& lhs, const Vector<T>& rhs) {
    if (lhs.size != rhs.size) {
        throw std::invalid_argument("Размеры векторов должны совпадать для вычитания!");
    }
    Vector<T> result(lhs.size);
    for (int i = 0; i < lhs.size; ++i) {
        result[i] = lhs.data[i] - rhs.data[i];
    }
    return result;
}

template <typename T>
T operator*(const Vector<T>& lhs, const Vector<T>& rhs) {
    if (lhs.size != rhs.size) {
        throw std::invalid_argument("Размеры векторов должны совпадать для скалярного произведения!");
    }
    T dotProduct = T();
    for (int i = 0; i < lhs.size; ++i) {
        dotProduct += lhs.data[i] * rhs.data[i];
    }
    return dotProduct;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const Vector<T>& vector) {
    os << "[ ";
    for (int i = 0; i < vector.size; ++i) {
        os << vector.data[i] << " ";
    }
    os << "]";
    return os;
}

template <typename T>
std::istream& operator>>(std::istream& is, Vector<T>& vector) {
    for (int i = 0; i < vector.size; ++i) {
        is >> vector.data[i];
    }
    return is;
}

// std::string

// ["a", "b"] + ["1", "2", "3"] = ["a", "b", "1", "2", "3"]
template <>
inline Vector<std::string> operator+(const Vector<std::string>& lhs, const Vector<std::string>& rhs) {
    Vector<std::string> result;
    for (int i = 0; i < lhs.getSize(); ++i) {
        result.pushBack(lhs[i]);
    }
    for (int i = 0; i < rhs.getSize(); ++i) {
        result.pushBack(rhs[i]);
    }
    return result;
}

// ["abc", "bd"] - ["bd", "ab"] = ["abc"]
template <>
inline Vector<std::string> operator-(const Vector<std::string>& lhs, const Vector<std::string>& rhs) {
    Vector<std::string> result;
    for (int i = 0; i < lhs.getSize(); ++i) {
        bool found = false;
        for (int j = 0; j < rhs.getSize(); ++j) {
            if (lhs[i] == rhs[j]) {
                found = true;
                break;
            }
        }
        if (!found) {
            result.pushBack(lhs[i]);
        }
    }
    return result;
}

// ["a", "b"] * ["1", "2", "3"] = ["a1", "a2", "a3", "b1", "b2", "b3"]
inline Vector<std::string> operator*(const Vector<std::string>& lhs, const Vector<std::string>& rhs) {
    Vector<std::string> result;
    for (int i = 0; i < lhs.getSize(); ++i) {
        for (int j = 0; j < rhs.getSize(); ++j) {
            result.pushBack(lhs[i] + rhs[j]);
        }
    }
    return result;
}

template <>
inline std::ostream& operator<<(std::ostream& os, const Vector<std::string>& vector) {
    os << "[";
    for (int i = 0; i < vector.getSize(); ++i) {
        os << "\"" << vector[i] << "\"";
        if (i + 1 < vector.getSize()) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

