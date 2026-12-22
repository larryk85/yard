#pragma once

#include <tuple>
#include <type_traits>

namespace yard {
   template <typename T>
   struct function_traits : function_traits<decltype(&std::remove_cvref_t<T>::operator())> {};

   template <typename R, typename... Args>
   struct function_traits<R(Args...)> {
      using result_type = R;
      using args_type   = std::tuple<Args...>;
   };

   template <typename R, typename... Args>
   struct function_traits<R(*)(Args...)> : function_traits<R(Args...)> {};

   template <typename C, typename R, typename... Args>
   struct function_traits<R(C::*)(Args...)> : function_traits<R(Args...)> {};
   template <typename C, typename R, typename... Args>
   struct function_traits<R(C::*)(Args...) const> : function_traits<R(Args...)> {};
   template <typename C, typename R, typename... Args>
   struct function_traits<R(C::*)(Args...) volatile> : function_traits<R(Args...)> {};
   template <typename C, typename R, typename... Args>
   struct function_traits<R(C::*)(Args...) const volatile> : function_traits<R(Args...)> {};

   template <typename T>
   using function_args_t = typename function_traits<T>::args_type;

   template <typename T>
   using function_result_t = typename function_traits<T>::result_type;

} // namespace yard