#pragma once

#include <cstdint>
#include <utility>

namespace yard {
   template <class Derived>
   struct sys_base {
      inline uint64_t page_size() noexcept {
         return static_cast<Derived&>(*this).page_size_impl();
      }

      template <auto... Prots>
      inline bool protect(void* addr, uint64_t len) noexcept {
         return static_cast<Derived&>(*this).template protect_impl<Prots...>(addr, len);
      }
   };
} // namespace yard