//
// Created by QinBu_Rua on 2026/8/2.
//

#ifndef RESTL_ARRAY_H
#define RESTL_ARRAY_H

#include <cstdint>
#include <initializer_list>
#include <optional>

namespace QinBuRua::ReStl {

template<typename T, std::uint32_t N>
    requires(N > 0)
class Array {
public:
    Array();
    Array(Array&& other) noexcept;
    Array(const Array& other);

    Array& operator=(Array&& other) noexcept;
    Array& operator=(const Array& other);

public:
    Array(std::initializer_list<T> list);
    explicit Array(const T& value);

public:
    T& operator[](std::uint32_t index);
    T  operator[](std::uint32_t index) const;

public:
    T& at(std::uint32_t index);
    T  at(std::uint32_t index) const;
    T& front();
    T& back();

    static std::uint32_t size();
    static std::uint32_t capacity();

    void insert(auto&& value, std::uint32_t index);
    template<std::ranges::input_range R>
    void insert_range(R&& range, std::uint32_t index);

    void erase(std::uint32_t index);
    void erase(std::uint32_t begin, std::uint32_t end);

    std::optional<std::uint32_t> find(const T& value, std::uint32_t begin = 0, std::uint32_t end = N) const;
    std::optional<std::uint32_t> find(const T* pointer, std::uint32_t begin = 0, std::uint32_t end = N) const;

    void inplace(auto&& value, std::uint32_t index);
    template<std::ranges::input_range R>
    void inplace_range(auto&& range, std::uint32_t index);

    void fill(const T& value);
    void swap(Array& other) noexcept;

public:
    class iterator {
    public:
        using difference_type = std::int32_t;
        using value_type      = T;
        using pointer         = T *;
        using reference       = T &;

        using iterator_concept = std::random_access_iterator_tag;

    public:
        iterator();
        iterator(iterator&& other) noexcept = default;
        iterator(const iterator& other)     = default;

        iterator& operator=(iterator&& other) noexcept = default;
        iterator& operator=(const iterator& other)     = default;

    public:
        explicit iterator(pointer ptr);

    public:
        iterator& operator++();
        iterator  operator++(int);
        iterator& operator--();
        iterator  operator--(int);
        reference operator*();
        reference operator->();

        iterator& operator+=(difference_type offset);
        iterator& operator-=(difference_type offset);
        iterator& operator[](difference_type offset);

        friend iterator        operator+(const iterator& it, difference_type offset);
        friend iterator        operator+(difference_type offset, const iterator& it);
        friend iterator        operator-(const iterator& it, difference_type offset);
        friend difference_type operator-(const iterator& lit, const iterator& rit);

        friend auto operator<=>(const iterator& lhs, const iterator& rhs) = default;

    private:
        pointer _pointer;
    };

public:
    iterator begin();
    iterator end();

private:
    T _value[N];

    template<std::ranges::input_range R> requires (std::ranges::forward_range<R> || std::ranges::sized_range<R>)
    void insert_range_bulk(R&& range, std::uint32_t index);
    template<std::ranges::input_range R> requires (std::ranges::input_range<R>)
    void insert_range_each(R&& range, std::uint32_t index);
};

}

#include "../src/Array.inl"

#endif //RESTL_ARRAY_H
