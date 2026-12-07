// How it works: items live in one contiguous block. When the block is full,
// we allocate one twice as large and copy everything over.
//   pushBack : O(1) amortized
//   index [] : O(1)
//   copy     : O(n)
#ifndef DYNAMICARRAY_H
#define DYNAMICARRAY_H

#include <utility>

template <typename T>
class DynamicArray {
private:
    T* data;
    int count;
    int capacity;

    // Double the capacity (start at 8) and move the items over. O(n)
    void grow() {
        int newCapacity = (capacity == 0) ? 8 : capacity * 2;
        T* bigger = new T[newCapacity];

        for (int i = 0; i < count; i++) {
            bigger[i] = std::move(data[i]);
        }

        delete[] data;
        data = bigger;
        capacity = newCapacity;
    }

    void copyFrom(const DynamicArray& other) {
        capacity = other.capacity;
        count = other.count;
        data = (capacity > 0) ? new T[capacity] : nullptr;

        for (int i = 0; i < count; i++) {
            data[i] = other.data[i];
        }
    }

public:
    DynamicArray() : data(nullptr), count(0), capacity(0) {}

    ~DynamicArray() { delete[] data; }

    DynamicArray(const DynamicArray& other) { copyFrom(other); }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this != &other) {
            delete[] data;
            copyFrom(other);
        }
        return *this;
    }

    DynamicArray(DynamicArray&& other) noexcept
        : data(other.data), count(other.count), capacity(other.capacity) {
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }

    DynamicArray& operator=(DynamicArray&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            count = other.count;
            capacity = other.capacity;
            other.data = nullptr;
            other.count = 0;
            other.capacity = 0;
        }
        return *this;
    }

    void pushBack(const T& value) {
        if (count == capacity) grow();
        data[count++] = value;
    }

    void popBack() { count--; }          // caller must check empty() first
    void clear() { count = 0; }

    T& operator[](int index) { return data[index]; }
    const T& operator[](int index) const { return data[index]; }
    T& front() { return data[0]; }
    T& back() { return data[count - 1]; }
    const T& back() const { return data[count - 1]; }

    int size() const { return count; }
    bool empty() const { return count == 0; }

    // Pointer iterators so range-based for loops work.
    T* begin() { return data; }
    T* end() { return data + count; }
    const T* begin() const { return data; }
    const T* end() const { return data + count; }
};

#endif
