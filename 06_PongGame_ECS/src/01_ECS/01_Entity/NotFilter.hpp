#ifndef __NOTFILTER_HPP__
#define __NOTFILTER_HPP__

template<typename T>
struct Not{
    using type = T;
};

template<typename T>
struct is_not : std::false_type {};

template<typename T>
struct is_not<Not<T>> : std::true_type {};

template<typename T>
struct unwrap { using type = T; };

template<typename T>
struct unwrap<Not<T>> { using type = T; };

template<typename T>
struct unwrap_not{
    using type = T;
};

template<typename T>
struct unwrap_not<Not<T>>{
    using type = T;
};

template<typename T>
using unwrap_not_t = typename unwrap_not<T>::type;

template<typename... Ts>
struct filter_not;

template<>
struct filter_not<>{
    using type = std::tuple<>;
};

template<typename T, typename... Ts>
struct tuple_prepend;

template<typename T, typename... Ts>
struct tuple_prepend<T,std::tuple<Ts...>>{
    using type = std::tuple<T, Ts...>; 
};

template<typename T, typename ... Rest>
struct filter_not<T, Rest...>{
    using rest = typename filter_not<Rest...>::type;

    using type = std::conditional_t<
                    is_not<T>::value,
                    rest,
                    typename tuple_prepend<T,rest>::type
                >;
};

template<typename ... Ts>
struct first_valid;

template<>
struct first_valid<>{
    using type = void;
};

template<typename T, typename ... Rest>
struct first_valid<T,Rest ...>{
    using type = std::conditional_t<
        is_not<T>::value,
        typename first_valid<Rest ...>::type,
        T
    >;
};

template<typename ... Ts>
using first_valid_t = typename first_valid<Ts ...>::type;

#endif /* __NOTFILTER_HPP__ */
