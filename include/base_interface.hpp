#include <iostream>
#include <tuple>
#include <string>
#include <utility>
#include <cstddef>


template <typename Tuple, typename Func, std::size_t... Is>
void for_each_in_tuple_impl(Tuple&& t, Func&& f, std::index_sequence<Is...>) {
   
    ((void)std::forward<Func>(f)(std::get<Is>(std::forward<Tuple>(t))), ...);
}


template <typename Tuple, typename Func>
void for_each_in_tuple(Tuple&& t, Func&& f) {
    constexpr std::size_t N = std::tuple_size_v<std::decay_t<Tuple>>;
    for_each_in_tuple_impl(
        std::forward<Tuple>(t),
        std::forward<Func>(f),
        std::make_index_sequence<N>{}
    );
}
