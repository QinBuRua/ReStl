//
// Created by QinBu_Rua on 2026/8/2.
//

#ifndef RESTL_ARRAY_INL
#define RESTL_ARRAY_INL

#include <stdexcept>
#include <algorithm>
#include <format>

namespace QinBuRua::ReStl {

namespace stdr = std::ranges;

template<typename T, std::uint32_t N>
    requires(N > 0)
Array<T, N>::Array() {
    for (auto i = 0; i < N; ++i) {
        _value[i] = T();
    }
}

template<typename T, std::uint32_t N>
    requires(N > 0)
Array<T, N>::Array(Array&& other) noexcept {
    for (auto i = 0; i < N; ++i) {
        _value[i] = std::move_if_noexcept(other._value[i]);
    }
}

template<typename T, std::uint32_t N>
    requires(N > 0)
Array<T, N>::Array(const Array& other) {
    for (auto i = 0; i < N; ++i) {
        _value[i] = other._value[i];
    }
}

template<typename T, std::uint32_t N>
    requires(N > 0)
Array<T, N>& Array<T, N>::operator=(Array&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    for (auto i = 0; i < N; ++i) {
        _value[i] = std::move_if_noexcept(other._value[i]);
    }
    return *this;
}

template<typename T, std::uint32_t N>
    requires(N > 0)
Array<T, N>& Array<T, N>::operator=(const Array& other) {
    if (this == &other) {
        return *this;
    }
    for (auto i = 0; i < N; ++i) {
        _value[i] = other._value[i];
    }
    return *this;
}

template<typename T, std::uint32_t N>
    requires(N > 0)
Array<T, N>::Array(std::initializer_list<T> list) {
    const auto end = std::min<std::uint32_t>(list.size(), N);

    for (auto i = 0; i < end; ++i) {
        _value[i] = list[i];
    }
}

template<typename T, std::uint32_t N>
    requires(N > 0)
Array<T, N>::Array(const T& value) {
    for (auto i = 0; i < N; ++i) {
        _value[i] = value;
    }
}

template<typename T, std::uint32_t N>
    requires(N > 0)
T& Array<T, N>::operator[](std::uint32_t index) {
    if (index >= N) {
        throw std::out_of_range("index out of range");
    }

    return _value[index];
}

template<typename T, std::uint32_t N>
    requires(N > 0)
T Array<T, N>::operator[](std::uint32_t index) const {
    if (index >= N) {
        throw std::out_of_range("index out of range");
    }

    return _value[index];
}

template<typename T, std::uint32_t N>
    requires(N > 0)
T& Array<T, N>::at(std::uint32_t index) {
    return _value[index];
}

template<typename T, std::uint32_t N>
    requires(N > 0)
T Array<T, N>::at(std::uint32_t index) const {
    return _value[index];
}

template<typename T, std::uint32_t N>
    requires(N > 0)
T& Array<T, N>::front() {
    return _value[0];
}

template<typename T, std::uint32_t N> requires (N > 0)
T& Array<T, N>::back() {
    return _value[N - 1];
}

template<typename T, std::uint32_t N>
    requires(N > 0)
std::uint32_t Array<T, N>::size() {
    return N;
}

template<typename T, std::uint32_t N> requires (N > 0)
std::uint32_t Array<T, N>::capacity() {
    return N;
}

template<typename T, std::uint32_t N> requires (N > 0)
void Array<T, N>::insert(auto&& value, std::uint32_t index) {
    if (index >= N) {
        throw std::out_of_range("index out of range");
    }
    for (auto i = N - 1; i > index; --i) {
        _value[i] = std::move_if_noexcept(_value[i - 1]);
    }
    _value[index] = std::forward<decltype(value)>(value);
}

template<typename T, std::uint32_t N> requires (N > 0)
template<std::ranges::input_range R>
void Array<T, N>::insert_range(R&& range, std::uint32_t index) {
    if constexpr (stdr::forward_range<R> || stdr::sized_range<R>) {
        insert_range_bulk(std::forward<R>(range), index);
    } else {
        insert_range_each(std::forward<R>(range), index);
    }
}

template<typename T, std::uint32_t N> requires (N > 0)
void Array<T, N>::erase(std::uint32_t index) {
    if (index >= N) {
        throw std::out_of_range("index out of range");
    }
    _value[index] = T();
}

template<typename T, std::uint32_t N> requires (N > 0)
void Array<T, N>::erase(std::uint32_t begin, std::uint32_t end) {
    if (end >= N || begin >= N) {
        throw std::out_of_range("index out of range");
    }

    for (; begin < end; ++begin) {
        _value[begin] = T();
    }
}

template<typename T, std::uint32_t N> requires (N > 0)
std::optional<std::uint32_t> Array<T, N>::find(const T& value, std::uint32_t begin, std::uint32_t end) const {
    for (; begin < end; ++begin) {
        if (_value[begin] == value) {
            return begin;
        }
    }
    return std::nullopt;
}

template<typename T, std::uint32_t N> requires (N > 0)
std::optional<std::uint32_t> Array<T, N>::find(const T* pointer, std::uint32_t begin, std::uint32_t end) const {
    for (; begin < end; ++begin) {
        if (&_value[begin] == pointer) {
            return begin;
        }
    }
    return std::nullopt;
}

template<typename T, std::uint32_t N> requires (N > 0)
void Array<T, N>::inplace(auto&& value, std::uint32_t index) {
    if (index >= N) {
        throw std::out_of_range("index out of range");
    }
    _value[index] = std::forward<decltype(value)>(value);
}

template<typename T, std::uint32_t N> requires (N > 0)
template<std::ranges::input_range R>
void Array<T, N>::inplace_range(auto&& range, std::uint32_t index) {
    if (index >= N) {
        throw std::out_of_range("index out of range");
    }

    if constexpr (stdr::sized_range<R>) {
        if (index + stdr::size(range) > N) {
            throw std::out_of_range("size of range out of range");
        }
    } else if (stdr::forward_range<R>) {
        if (index + stdr::distance(range) > N) {
            throw std::out_of_range("size of range out of range");
        }
    }

    for (auto&& value: range) {
        if constexpr (std::is_lvalue_reference_v<R>) {
            _value[index] = value;
        } else {
            _value[index] = std::move_if_noexcept(value);
        }

        ++index;
        if constexpr (!(stdr::sized_range<R> || stdr::forward_range<R>)) {
            if (index >= N) {
                throw std::out_of_range("size of range out of range");
            }
        }
    }
}

template<typename T, std::uint32_t N>
    requires(N > 0)
void Array<T, N>::fill(const T& value) {
    for (auto i = 0; i < N; ++i) {
        _value[i] = value;
    }
}

template<typename T, std::uint32_t N>
    requires(N > 0)
void Array<T, N>::swap(Array& other) noexcept {
    if (this == &other) {
        return;
    }
    for (auto i = 0; i < N; ++i) {
        std::swap(_value[i], other._value[i]);
    }
}

template<typename T, std::uint32_t N> requires (N > 0)
Array<T, N>::iterator::iterator() : _pointer{nullptr} {
}

template<typename T, std::uint32_t N> requires (N > 0)
Array<T, N>::iterator::iterator(pointer ptr) : _pointer{ptr} {
}

template<typename T, std::uint32_t N> requires (N > 0)
Array<T, N>::iterator& Array<T, N>::iterator::operator++() {
    ++_pointer;
    return *this;
}

template<typename T, std::uint32_t N> requires (N > 0)
Array<T, N>::iterator Array<T, N>::iterator::operator++(int) {
    iterator temp = *this;
    ++_pointer;
    return temp;
}

template<typename T, std::uint32_t N> requires (N > 0)
Array<T, N>::iterator& Array<T, N>::iterator::operator--() {
    --_pointer;
    return *this;
}

template<typename T, std::uint32_t N> requires (N > 0)
Array<T, N>::iterator Array<T, N>::iterator::operator--(int) {
    iterator temp = *this;
    --_pointer;
    return temp;
}

template<typename T, std::uint32_t N> requires (N > 0)
Array<T, N>::iterator::reference Array<T, N>::iterator::operator*() {
    return *_pointer;
}

template<typename T, std::uint32_t N> requires (N > 0)
Array<T, N>::iterator::reference Array<T, N>::iterator::operator->() {
    return *_pointer;
}

template<typename T, std::uint32_t N> requires (N > 0)
Array<T, N>::iterator& Array<T, N>::iterator::operator+=(difference_type offset) {
    _pointer += offset;
    return *this;
}

template<typename T, std::uint32_t N> requires (N > 0)
Array<T, N>::iterator& Array<T, N>::iterator::operator-=(difference_type offset) {
    _pointer -= offset;
    return *this;
}

template<typename T, std::uint32_t N> requires (N > 0)
Array<T, N>::iterator& Array<T, N>::iterator::operator[](difference_type offset) {
    return *(_pointer + offset);
}

template<typename T, std::uint32_t N> requires (N > 0)
typename Array<T, N>::iterator Array<T, N>::begin() {
    return iterator{_value};
}

template<typename T, std::uint32_t N> requires (N > 0)
typename Array<T, N>::iterator Array<T, N>::end() {
    return iterator{_value + N};
}

template<typename T, std::uint32_t N> requires (N > 0)
template<std::ranges::input_range R> requires (stdr::forward_range<R> || stdr::sized_range<R>)
void Array<T, N>::insert_range_bulk(R&& range, std::uint32_t index) {
    if (index >= N) {
        throw std::out_of_range("index out of range");
    }

    std::uint32_t rangeSize = 0;
    if constexpr (stdr::sized_range<R>) {
        rangeSize = stdr::size(range);
    } else {
        rangeSize = stdr::distance(range.begin(), range.end());
    }

    if (rangeSize == 0) {
        return;
    }
    if (index + rangeSize > N) {
        throw std::out_of_range("size of range out of range");
    }

    for (auto i = N - 1; i >= index + rangeSize; --i) {
        _value[i] = std::move_if_noexcept(_value[i - rangeSize]);
    }

    std::uint32_t i = index;
    for (auto&& value: range) {
        if constexpr (std::is_lvalue_reference_v<R>) {
            _value[i] = value;
        } else {
            _value[i] = std::move_if_noexcept(value);
        }
        ++i;
    }
}

template<typename T, std::uint32_t N> requires (N > 0)
template<std::ranges::input_range R> requires (std::ranges::input_range<R>)
void Array<T, N>::insert_range_each(R&& range, std::uint32_t index) {
    if (index >= N) {
        throw std::out_of_range("index out of range");
    }

    std::uint32_t i = index;
    for (auto&& value: range) {
        if constexpr (std::is_lvalue_reference_v<R>) {
            insert(value, i);
        } else {
            insert(std::move(value), i);
        }

        ++i;
        if (i >= N) {
            throw std::out_of_range("size of range out of range");
        }
    }
}

template<typename T, std::uint32_t N>
typename  Array<T, N>::iterator operator+(const typename Array<T, N>::iterator&           it,
                                typename Array<T, N>::iterator::difference_type offset) {
    auto result = it;
    result      += offset;
    return result;
}

template<typename T, std::uint32_t N>
Array<T, N>::iterator operator+(typename Array<T, N>::iterator::difference_type offset,
                                const typename Array<T, N>::iterator&           it) {
    auto result = it;
    result      += offset;
    return result;
}

template<typename T, std::uint32_t N>
Array<T, N>::iterator operator-(const typename Array<T, N>::iterator&           it,
                                typename Array<T, N>::iterator::difference_type offset) {
    auto result = it;
    result      -= offset;
    return result;
}

template<typename T, std::uint32_t N>
Array<T, N>::iterator::difference_type operator-(const typename Array<T, N>::iterator& lit,
                                                 const typename Array<T, N>::iterator& rit) {
    return rit._point - lit._point;
}

}

#endif //RESTL_ARRAY_INL
