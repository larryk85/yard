#include "catch2/catch_test_macros.hpp"
#include <utility>
#define CATCH_CONFIG_WINDOWS_SEH
#include <catch2/catch_all.hpp>

#include <string>
#include <iostream>
#include <type_traits>
#include <tuple>
#include <utility>

#include <bitset>

#include <yard/sys.hpp>
#include <yard/yard.hpp>
#include <yard/function_traits.hpp>

using namespace yard;


extern int foo(float, int);

YARD_DISPATCH(int, foo, float a, int b)

template <auto DefaultFunc>
struct function_generator {
   using return_t = function_result_t<decltype(DefaultFunc)>;
   using args_t   = function_args_t<decltype(DefaultFunc)>;
   constexpr static size_t arg_count = std::tuple_size_v<std::decay_t<args_t>>;

      //return []__attribute__((naked, no_stack_protector))(Args...) -> return_t {
   template <typename... Args>
   constexpr static decltype(auto) make_impl() {
      return [](Args...) -> return_t {
         __asm__ volatile ("leaq 8(%%rsp), %%rsp; jmp 0xffffff; ud2;"::);
         return {};
      };
   }

   template <std::size_t... Is>
   constexpr static decltype(auto) decompose_args(std::index_sequence<Is...>) {
      return make_impl<std::tuple_element<Is, args_t>...>();
   }

   constexpr static decltype(auto) make() {
      return decompose_args(std::make_index_sequence<arg_count>{});
   }
};

 auto maker(){
   return []__attribute__((naked, no_stack_protector))(float a, int b) {
      __asm__ volatile ("leaq 8(%%rsp), %%rsp; jmp 0xffffff; ud2;"::);
      return int(a+b);
   };
}


int foo1(float a, int b) {
   return a+b;
}

int foo2(float a, int b) {
   return a*b;
}

TEST_CASE("sys Tests", "[sys_tests]") {
   SECTION("Check sys") {
      auto info = sys();

      std::cout << "Info " << info.page_size() << std::endl;

      function_generator<foo1> gen;
      //auto foop = gen.make();
      patch_call_site(foo, foo1);

      REQUIRE(foo(113, 2343) == 2456);
      REQUIRE(foo(33, 433) == 466);

      patch_call_site(foo, foo2);


      REQUIRE(foo(113, 2343) == (113*2343));
      REQUIRE(foo(33, 433) == (33*433));
   }

}