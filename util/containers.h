#ifndef UTIL_CONTAINERS_H
#define UTIL_CONTAINERS_H

#include <type_traits>

template <typename... Ts>
struct TypePack {
    static constexpr size_t count = sizeof...(Ts);
};

// TypePack Utilities: compute the index of a given type within a TypePack
// Returns the compile-time index of T within TypePack<...>

// Primary template (undefined until specialization)
template <typename T, typename Pack>
struct IndexOf;

// Specialization: first element matches T → index = 0
template <typename T, typename... Rest>
struct IndexOf<T, TypePack<T, Rest...>> {
    static constexpr int count = 0; 
};

// Recursive case: advance by one and search in remaining types
template <typename T, typename First, typename... Rest>
struct IndexOf<T, TypePack<First, Rest...> > {
    static constexpr int count = 1+IndexOf<T, TypePack<Rest...>>::count;
};  

#endif