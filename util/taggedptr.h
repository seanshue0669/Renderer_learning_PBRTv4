#ifndef UTIL_TAGGEDPTR_H
#define UTIL_TAGGEDPTR_H


#include <util/containers.h>
#include <type_traits>

namespace detail {

template <typename F, typename R, typename T>
R Dispatch(F &&func, const void *ptr, int index) {
    return func((const T*)ptr);
}
template <typename F, typename R, typename T>
R Dispatch(F &&func,void *ptr, int index) {
    return func((T*)ptr);
}

template <typename F, typename R, typename T0, typename T1>
R Dispatch(F &&func, const void *ptr, int index) {
    if(index == 0)
        return func((const T0*)ptr);
    return func((const T1*)ptr);
}
template <typename F, typename R, typename T0, typename T1>
R Dispatch(F &&func,void *ptr, int index) {
    if(index == 0)
        return func((T0*)ptr); 
    return func((T1*)ptr);
}


template <typename F, typename R, typename T0, typename T1, typename T2>
R Dispatch(F &&func, const void *ptr, int index) {
    switch (index)
    {
    case 0:    
        return func((const T0*)ptr);    
    case 1:
        return func((const T1*)ptr); 
    default:
        return func((const T2*)ptr); 
    }
}
template <typename F, typename R, typename T0, typename T1, typename T2>
R Dispatch(F &&func,void *ptr, int index) {
    switch (index)
    {
        case 0:    
            return func((T0*)ptr);    
        case 1:
            return func((T1*)ptr); 
        default:
            return func((T2*)ptr); 
    }
}

template <typename F, typename R, typename T0, typename T1, typename T2, typename T3>
R Dispatch(F &&func, const void *ptr, int index) {
    switch (index) {
    case 0:
        return func((const T0 *)ptr);
    case 1:
        return func((const T1 *)ptr);
    case 2:
        return func((const T2 *)ptr);
    default:
        return func((const T3 *)ptr);
    }
}
template <typename F, typename R, typename T0, typename T1, typename T2, typename T3>
R Dispatch(F &&func, void *ptr, int index) {
    switch (index) {
    case 0:
        return func((T0 *)ptr);
    case 1:
        return func((T1 *)ptr);
    case 2:
        return func((T2 *)ptr);
    default:
        return func((T3 *)ptr);
    }
}

template <typename F, typename R, typename T0, typename T1, typename T2, typename T3, typename T4>
R Dispatch(F &&func, const void *ptr, int index) {
    switch (index) {
    case 0:
        return func((const T0 *)ptr);
    case 1:
        return func((const T1 *)ptr);
    case 2:
        return func((const T2 *)ptr);
    case 3:
        return func((const T3 *)ptr);
    default:
        return func((const T4 *)ptr);
    }
}
template <typename F, typename R, typename T0, typename T1, typename T2, typename T3, typename T4>
R Dispatch(F &&func, void *ptr, int index) {
    switch (index) {
    case 0:
        return func((T0 *)ptr);
    case 1:
        return func((T1 *)ptr);
    case 2:
        return func((T2 *)ptr);
    case 3:
        return func((T3 *)ptr);
    default:
        return func((T4 *)ptr);
    }
}

template <typename F, typename R, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
R Dispatch(F &&func, const void *ptr, int index) {
    switch (index) {
    case 0:
        return func((const T0 *)ptr);
    case 1:
        return func((const T1 *)ptr);
    case 2:
        return func((const T2 *)ptr);
    case 3:
        return func((const T3 *)ptr);
    case 4:
        return func((const T4 *)ptr);
    default:
        return func((const T5 *)ptr);
    }
}
template <typename F, typename R, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
R Dispatch(F &&func, void *ptr, int index) {
    switch (index) {
    case 0:
        return func((T0 *)ptr);
    case 1:
        return func((T1 *)ptr);
    case 2:
        return func((T2 *)ptr);
    case 3:
        return func((T3 *)ptr);
    case 4:
        return func((T4 *)ptr);
    default:
        return func((T5 *)ptr);
    }
}

template <typename F, typename R, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
R Dispatch(F &&func, const void *ptr, int index) {
    switch (index) {
    case 0:
        return func((const T0 *)ptr);
    case 1:
        return func((const T1 *)ptr);
    case 2:
        return func((const T2 *)ptr);
    case 3:
        return func((const T3 *)ptr);
    case 4:
        return func((const T4 *)ptr);
    case 5:
        return func((const T5 *)ptr);
    default:
        return func((const T6 *)ptr);
    }
}

template <typename F, typename R, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6>
R Dispatch(F &&func, void *ptr, int index) {
    switch (index) {
    case 0:
        return func((T0 *)ptr);
    case 1:
        return func((T1 *)ptr);
    case 2:
        return func((T2 *)ptr);
    case 3:
        return func((T3 *)ptr);
    case 4:
        return func((T4 *)ptr);
    case 5:
        return func((T5 *)ptr);
    default:
        return func((T6 *)ptr);
    }
}
template <typename F, typename R, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7>
R Dispatch(F &&func, const void *ptr, int index) {
    switch (index) {
    case 0:
        return func((const T0 *)ptr);
    case 1:
        return func((const T1 *)ptr);
    case 2:
        return func((const T2 *)ptr);
    case 3:
        return func((const T3 *)ptr);
    case 4:
        return func((const T4 *)ptr);
    case 5:
        return func((const T5 *)ptr);
    case 6:
        return func((const T6 *)ptr);
    default:
        return func((const T7 *)ptr);
    }
}

template <typename F, typename R, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5, typename T6, typename T7>
R Dispatch(F &&func, void *ptr, int index) {
    switch (index) {
    case 0:
        return func((T0 *)ptr);
    case 1:
        return func((T1 *)ptr);
    case 2:
        return func((T2 *)ptr);
    case 3:
        return func((T3 *)ptr);
    case 4:
        return func((T4 *)ptr);
    case 5:
        return func((T5 *)ptr);
    case 6:
        return func((T6 *)ptr);
    default:
        return func((T7 *)ptr);
    }
}
template <typename F, typename R, typename T0, typename T1, typename T2, typename T3,
          typename T4, typename T5, typename T6, typename T7, typename... Ts,
          typename = typename std::enable_if_t<(sizeof...(Ts) > 0)>>
R Dispatch(F &&func, const void *ptr, int index) {

    switch (index) {
    case 0:
        return func((const T0 *)ptr);
    case 1:
        return func((const T1 *)ptr);
    case 2:
        return func((const T2 *)ptr);
    case 3:
        return func((const T3 *)ptr);
    case 4:
        return func((const T4 *)ptr);
    case 5:
        return func((const T5 *)ptr);
    case 6:
        return func((const T6 *)ptr);
    case 7:
        return func((const T7 *)ptr);
    default:
        return Dispatch<F, R, Ts...>(func, ptr, index - 8);
    }
}

template <typename F, typename R, typename T0, typename T1, typename T2, typename T3,
          typename T4, typename T5, typename T6, typename T7, typename... Ts,
          typename = typename std::enable_if_t<(sizeof...(Ts) > 0)>>
R Dispatch(F &&func, void *ptr, int index) {

    switch (index) {
    case 0:
        return func((T0 *)ptr);
    case 1:
        return func((T1 *)ptr);
    case 2:
        return func((T2 *)ptr);
    case 3:
        return func((T3 *)ptr);
    case 4:
        return func((T4 *)ptr);
    case 5:
        return func((T5 *)ptr);
    case 6:
        return func((T6 *)ptr);
    case 7:
        return func((T7 *)ptr);
    default:
        return Dispatch<F, R, Ts...>(func, ptr, index - 8);
    }
}

template <typename... Ts>
struct IsSameType;

template <>
struct IsSameType<> {
    static constexpr bool value = true;
};

template <typename T>
struct IsSameType<T> {
    static constexpr bool value = true;
};

template <typename T, typename U, typename... Ts>
struct IsSameType<T, U, Ts...> {
    static constexpr bool value = (std::is_same_v<T, U> && IsSameType<U, Ts...>::value);
};

template <typename... Ts>
struct SameType;

template <typename T, typename... Ts>
struct SameType<T, Ts...> {
    using type = T;
    static_assert(IsSameType<T, Ts...>::value, "Not all types in pack are the same");
};

template<typename F,typename ...Ts>
struct ReturnType
{
    using type = typename SameType<typename std::invoke_result_t<F,Ts *>...>::type;
};
template <typename F, typename... Ts>
struct ReturnTypeConst {
    using type = typename SameType<typename std::invoke_result_t<F, const Ts *>...>::type;
};    
}

template <typename... Ts>
class TaggedPointer {
public:
    using Types = TypePack<Ts...>;
    TaggedPointer() = default;
    // Coonstructor
    template <typename T>
    TaggedPointer(T* ptr){
        uint64_t iptr = reinterpret_cast<uint64_t>(ptr);
        constexpr unsigned int type = TypeIndex<T>();
        bits = iptr | ((uint64_t)type << tagShift);
    }

    // Get TagIndex
    template <typename T>
    static constexpr unsigned int TypeIndex() {
        using Tp = typename std::remove_cv_t<T>;
        if constexpr (std::is_same_v<Tp, std::nullptr_t>)
            return 0;
        else
            return 1+IndexOf<Tp, Types>::count;
    }

    // Getter for ptr & tag
    void* ptr() { return reinterpret_cast<void*>(bits & ptrMask);}
    const void* ptr() const { return reinterpret_cast<const void*>(bits & ptrMask);}
    
    unsigned int Tag() const { return ( bits & tagMask) >> tagShift; }
    
    // Tagged pointer type check and cast helpers
    template <typename T>
    bool Is() const { return Tag() == TypeIndex<T>();}

    template <typename T> 
    T* Cast() { 
        return reinterpret_cast<T*>(ptr());
    }

    template <typename T>
    const T* Cast() const{
        return reinterpret_cast<const T*>(ptr());
    }

    template <typename T>
    T* CastOrNullptr(){
    if (Is<T>())
            return reinterpret_cast<T *>(ptr());
        else
            return nullptr;
    }

    template <typename T>
    const T* CastOrNullptr() const{
    if (Is<T>())
            return reinterpret_cast<const T *>(ptr());
        else
            return nullptr;
    }

    // Invokes the stored object via the given callable
    template <typename F>
    decltype(auto) Dispatch(F&& func) {
        using R = typename detail::ReturnType<F,Ts...>::type;
        return detail::Dispatch<F, R, Ts...>(func, ptr(), Tag() - 1);
    }

    template <typename F>
    decltype(auto) Dispatch (F&& func) const {
        using R = typename detail::ReturnTypeConst<F,Ts...>::type;
        return detail::Dispatch<F, R, Ts...>(func, ptr(), Tag() - 1);
    }

private:

    // TaggedPointer Private Members
    static constexpr int tagShift = 57;
    static constexpr int tagBits = 64 - tagShift;  // = 7
    // Mask
    static constexpr uint64_t tagMask = ((1ull << tagBits) - 1) << tagShift;
    static constexpr uint64_t ptrMask = ~tagMask;
    
    uint64_t bits = 0;
};

#endif