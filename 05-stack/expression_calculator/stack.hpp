#ifndef DSA_CUSTOM_STACK_HPP
#define DSA_CUSTOM_STACK_HPP

#include <cstddef>
#include <exception>
#include <string>

namespace dsa {

class StackException : public std::exception {
private:
    std::string message_;
public:
    explicit StackException(const std::string& msg) : message_("StackException: " + msg) {}
    const char* what() const noexcept override { return message_.c_str(); }
};

// ============================================================================
// Custom Dynamic Stack<T> (Raw-Array Backed, Zero STL Containers)
// ============================================================================
template <typename T>
class Stack {
private:
    T* data_;
    size_t capacity_;
    size_t count_;

    void grow() {
        size_t newCap = (capacity_ == 0) ? 16 : capacity_ * 2;
        T* next = new T[newCap];
        for (size_t i = 0; i < count_; ++i) {
            next[i] = data_[i];
        }
        delete[] data_;
        data_ = next;
        capacity_ = newCap;
    }

public:
    explicit Stack(size_t initialCapacity = 16)
        : data_(nullptr), capacity_(initialCapacity > 0 ? initialCapacity : 16), count_(0) {
        data_ = new T[capacity_];
    }

    Stack(const Stack& other)
        : data_(new T[other.capacity_]), capacity_(other.capacity_), count_(other.count_) {
        for (size_t i = 0; i < count_; ++i) data_[i] = other.data_[i];
    }

    Stack& operator=(const Stack& other) {
        if (this == &other) return *this;
        T* next = new T[other.capacity_];
        for (size_t i = 0; i < other.count_; ++i) next[i] = other.data_[i];
        delete[] data_;
        data_ = next;
        capacity_ = other.capacity_;
        count_ = other.count_;
        return *this;
    }

    Stack(Stack&& other) noexcept
        : data_(other.data_), capacity_(other.capacity_), count_(other.count_) {
        other.data_ = nullptr;
        other.capacity_ = 0;
        other.count_ = 0;
    }

    Stack& operator=(Stack&& other) noexcept {
        if (this == &other) return *this;
        delete[] data_;
        data_ = other.data_;
        capacity_ = other.capacity_;
        count_ = other.count_;
        other.data_ = nullptr;
        other.capacity_ = 0;
        other.count_ = 0;
        return *this;
    }

    ~Stack() { delete[] data_; }

    bool isEmpty() const noexcept { return count_ == 0; }
    size_t size() const noexcept { return count_; }

    void push(const T& value) {
        if (count_ == capacity_) grow();
        data_[count_++] = value;
    }

    T pop() {
        if (count_ == 0) {
            throw StackException("Cannot pop from an empty stack.");
        }
        return data_[--count_];
    }

    const T& peek() const {
        if (count_ == 0) {
            throw StackException("Cannot peek an empty stack.");
        }
        return data_[count_ - 1];
    }

    void clear() noexcept { count_ = 0; }
};

// ============================================================================
// Lightweight Dynamic ArrayList<T> (Raw-Array Backed for Token Lists)
// ============================================================================
template <typename T>
class ArrayList {
private:
    T* data_;
    size_t capacity_;
    size_t count_;

    void grow() {
        size_t newCap = (capacity_ == 0) ? 16 : capacity_ * 2;
        T* next = new T[newCap];
        for (size_t i = 0; i < count_; ++i) next[i] = data_[i];
        delete[] data_;
        data_ = next;
        capacity_ = newCap;
    }

public:
    explicit ArrayList(size_t initialCapacity = 16)
        : data_(new T[initialCapacity > 0 ? initialCapacity : 16]),
          capacity_(initialCapacity > 0 ? initialCapacity : 16),
          count_(0) {}

    ArrayList(const ArrayList& other)
        : data_(new T[other.capacity_]), capacity_(other.capacity_), count_(other.count_) {
        for (size_t i = 0; i < count_; ++i) data_[i] = other.data_[i];
    }

    ArrayList& operator=(const ArrayList& other) {
        if (this == &other) return *this;
        T* next = new T[other.capacity_];
        for (size_t i = 0; i < other.count_; ++i) next[i] = other.data_[i];
        delete[] data_;
        data_ = next;
        capacity_ = other.capacity_;
        count_ = other.count_;
        return *this;
    }

    ArrayList(ArrayList&& other) noexcept
        : data_(other.data_), capacity_(other.capacity_), count_(other.count_) {
        other.data_ = nullptr;
        other.capacity_ = 0;
        other.count_ = 0;
    }

    ArrayList& operator=(ArrayList&& other) noexcept {
        if (this == &other) return *this;
        delete[] data_;
        data_ = other.data_;
        capacity_ = other.capacity_;
        count_ = other.count_;
        other.data_ = nullptr;
        other.capacity_ = 0;
        other.count_ = 0;
        return *this;
    }

    ~ArrayList() { delete[] data_; }

    void pushBack(const T& item) {
        if (count_ == capacity_) grow();
        data_[count_++] = item;
    }

    size_t size() const noexcept { return count_; }
    bool isEmpty() const noexcept { return count_ == 0; }

    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }

    void reverse() {
        for (size_t i = 0; i < count_ / 2; ++i) {
            T tmp = data_[i];
            data_[i] = data_[count_ - 1 - i];
            data_[count_ - 1 - i] = tmp;
        }
    }
};

} // namespace dsa

#endif // DSA_CUSTOM_STACK_HPP
