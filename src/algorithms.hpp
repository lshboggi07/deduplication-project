#pragma once

#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cstdint>
#include <memory>
#include <cstddef>

using Value = std::int32_t;
using Array = std::vector<Value>;

struct MemoryTracker {
    static inline std::size_t current = 0;
    static inline std::size_t peak = 0;

    static void reset() {
        current = 0;
        peak = 0;
    }
};

template<class T>
struct TrackingAllocator {
    using value_type = T;

    TrackingAllocator() noexcept = default;

    template<class U>
    TrackingAllocator(const TrackingAllocator<U>&) noexcept {}

    T* allocate(std::size_t n) {
        T* p = std::allocator<T>{}.allocate(n);
        MemoryTracker::current += n * sizeof(T);
        MemoryTracker::peak = std::max(
            MemoryTracker::peak,
            MemoryTracker::current
        );
        return p;
    }

    void deallocate(T* p, std::size_t n) noexcept {
        MemoryTracker::current -= n * sizeof(T);
        std::allocator<T>{}.deallocate(p, n);
    }

    template<class U>
    bool operator==(const TrackingAllocator<U>&) const noexcept {
        return true;
    }

    template<class U>
    bool operator!=(const TrackingAllocator<U>&) const noexcept {
        return false;
    }
};

template<class Alloc>
using AllocArray = std::vector<Value, Alloc>;

template<class Alloc>
AllocArray<Alloc> brute_impl(const Array& input) {
    AllocArray<Alloc> result;

    for (Value x : input) {
        if (std::find(result.begin(), result.end(), x)
            == result.end()) {
            result.push_back(x);
        }
    }
    return result;
}

template<class Vec>
void merge_sort(Vec& a, Vec& buffer,
                std::size_t left, std::size_t right) {
    if (right - left <= 1) return;

    std::size_t mid = left + (right - left) / 2;

    merge_sort(a, buffer, left, mid);
    merge_sort(a, buffer, mid, right);

    std::size_t i = left, j = mid, k = left;

    while (i < mid && j < right) {
        if (a[i] <= a[j])
            buffer[k++] = a[i++];
        else
            buffer[k++] = a[j++];
    }

    while (i < mid) buffer[k++] = a[i++];
    while (j < right) buffer[k++] = a[j++];

    for (k = left; k < right; ++k)
        a[k] = buffer[k];
}

template<class Alloc>
AllocArray<Alloc> sort_impl(const Array& input) {
    AllocArray<Alloc> sorted(input.begin(), input.end());
    AllocArray<Alloc> buffer(sorted.size());

    merge_sort(sorted, buffer, 0, sorted.size());

    AllocArray<Alloc> result;

    for (Value x : sorted) {
        if (result.empty() || result.back() != x)
            result.push_back(x);
    }
    return result;
}

template<class Alloc>
AllocArray<Alloc> hash_impl(const Array& input) {
    std::unordered_set<
        Value,
        std::hash<Value>,
        std::equal_to<Value>,
        Alloc
    > seen;

    AllocArray<Alloc> result;

    for (Value x : input) {
        if (seen.insert(x).second)
            result.push_back(x);
    }
    return result;
}

inline Array brute_force(const Array& input) {
    return brute_impl<std::allocator<Value>>(input);
}

inline Array sort_scan(const Array& input) {
    return sort_impl<std::allocator<Value>>(input);
}

inline Array hash_set(const Array& input) {
    return hash_impl<std::allocator<Value>>(input);
}
