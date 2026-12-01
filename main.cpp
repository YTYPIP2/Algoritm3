#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

template <class T>
class Vector {
    std::size_t length = 0;
    std::size_t space = 0;
    std::unique_ptr<T[]> data;

    // выделение нового массива
    void reserve(std::size_t newSpace) {
        auto next = std::make_unique<T[]>(newSpace);
        for (std::size_t i = 0; i < length; ++i)
            next[i] = data[i];
        data = std::move(next);
        space = newSpace;
    }

public:
    Vector() = default;

    explicit Vector(std::size_t count) {
        resize(count);
    }

    ~Vector() = default;

    void push_back(T value) {
        if (length == space)
            reserve(space == 0 ? 1 : space * 2);
        data[length] = value;
        ++length;
    }

    void pop_back() {
        if (length == 0)
            throw std::out_of_range("Empty vector");
        data[length - 1] = T{};
        --length;
    }

    // изменение числа элементов
    void resize(std::size_t count) {
        if (count > space)
            reserve(count);
        for (std::size_t i = count; i < length; ++i)
            data[i] = T{};
        length = count;
    }

    std::size_t capacity() const {
        return space;
    }

    void print() const {
        for (std::size_t i = 0; i < length; ++i) {
            if (i != 0)
                std::cout << ' ';
            std::cout << data[i];
        }
        std::cout << '\n';
    }
};

int main() {
    Vector<int> numbers;
    std::cout << "Empty capacity: " << numbers.capacity() << '\n';
    for (int value : {10, 20, 30})
        numbers.push_back(value);
    std::cout << "Push (cap " << numbers.capacity() << "): ";
    numbers.print();

    numbers.pop_back();
    std::cout << "Pop: ";
    numbers.print();

    numbers.resize(5);
    std::cout << "Grow (cap " << numbers.capacity() << "): ";
    numbers.print();

    numbers.resize(1);
    std::cout << "Shrink (cap " << numbers.capacity() << "): ";
    numbers.print();

    numbers.resize(3);
    std::cout << "Regrow: ";
    numbers.print();

    Vector<int> sized(2);
    std::cout << "Sized (cap " << sized.capacity() << "): ";
    sized.print();

    sized.resize(0);
    try {
        sized.pop_back();
    } catch (const std::out_of_range& error) {
        std::cout << "Error: " << error.what() << '\n';
    }
}
