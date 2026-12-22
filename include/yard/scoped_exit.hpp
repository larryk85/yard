#pragma once

#include <utility>

namespace yard {
   template <typename Func>
   struct scoped_exit {
      explicit scoped_exit(Func&& fn) : func(std::forward<Func&&>(fn)) {}
      scoped_exit(const scoped_exit&)            = delete;
      scoped_exit& operator=(const scoped_exit&) = delete;
      scoped_exit(scoped_exit&&)                 = delete;
      scoped_exit& operator=(scoped_exit&&)      = delete;
      ~scoped_exit() { func(); }

      Func func;
   };
} // namespace yard