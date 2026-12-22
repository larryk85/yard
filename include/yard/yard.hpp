#pragma once

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <unistd.h>

#include <span>
#include <sys/mman.h>

#include "scoped_exit.hpp"
#include "sys.hpp"

namespace yard {
   static inline bool patch_call_site(auto base_func, auto dest_func) {
      auto func_i = reinterpret_cast<uintptr_t>(base_func);
      uint64_t page_size    = sys().page_size();
      uintptr_t page_start  = func_i & ~(page_size-1);
      uintptr_t full_length = func_i - page_start;
      auto page_addr = reinterpret_cast<void*>(page_start);
      if (sys().protect<prot_t::Read, prot_t::Write, prot_t::Exec>(page_addr,full_length)) {
         uint8_t* naddr  = (uint8_t*)base_func;
         int32_t  pc_rel = ((uintptr_t)dest_func) - ((uintptr_t)base_func) - 5;
         naddr[0] = 0xe9;
         std::memcpy(++naddr, &pc_rel, sizeof(pc_rel));
         return sys().protect<prot_t::Read, prot_t::Exec>(page_addr, full_length);
      } else {
         return false;
      }
   }
} // namespace yard