//
// Created by QinBu_Rua on 2026/8/2.
//

#ifndef RESTL_ARRAY_H
#define RESTL_ARRAY_H

#include <cstdint>
#include <initializer_list>
#include <optional>

namespace QinBuRua::ReStl {

template<typename Value, std::uint32_t SIZE>
    requires(SIZE > 0)
class Array {
    using value_type      = Value;
    using size_type       = std::uint32_t;
    using difference_type = std::int64_t;

    using reference     = Value &;
    using pointer       = Value *;
    using const_pointer = const Value *;

    using iterator       = Value *;
    using const_iterator = const Value *;

public:
    Array();
    Array(Array&& other) noexcept;
    Array(const Array& other);

    Array& operator=(Array&& other) noexcept;
    Array& operator=(const Array& other);

public:
    Array(std::initializer_list<Value> list);
    explicit Array(const Value& value);

public:
    Value& operator[](std::uint32_t index);
    Value  operator[](std::uint32_t index) const;

public:
    Value& at(std::uint32_t index);
    Value  at(std::uint32_t index) const;
    Value& front();
    Value& back();

    static std::uint32_t size();
    static std::uint32_t capacity();

    void insert(auto&& value, std::uint32_t index);
    template<std::ranges::input_range R>
    void insert_range(R&& range, std::uint32_t index);

    void erase(std::uint32_t index);
    void erase(std::uint32_t begin, std::uint32_t end);

    std::optional<std::uint32_t> find(const Value& value, std::uint32_t begin = 0, std::uint32_t end = SIZE) const;
    std::optional<std::uint32_t> find(const Value* pointer, std::uint32_t begin = 0, std::uint32_t end = SIZE) const;

    void inplace(auto&& value, std::uint32_t index);
    template<std::ranges::input_range R>
    void inplace_range(auto&& range, std::uint32_t index);

    void fill(const Value& value);
    void swap(Array& other) noexcept;

private:
    Value _value[SIZE];

    template<std::ranges::input_range R> requires (std::ranges::forward_range<R> || std::ranges::sized_range<R>)
    void insert_range_bulk(R&& range, std::uint32_t index);
    template<std::ranges::input_range R> requires (std::ranges::input_range<R>)
    void insert_range_each(R&& range, std::uint32_t index);
};

}

#include "../src/Array.inl"

#endif //RESTL_ARRAY_H
