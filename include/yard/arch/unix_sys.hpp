#pragma once

#include <unistd.h>
#include <sys/mman.h>
#include <iostream>

#include "../sys_base.hpp"

namespace yard {
   enum class unix_prot : uint32_t {
      Read  = PROT_READ,
      Write = PROT_WRITE,
      Exec  = PROT_EXEC,
      None  = PROT_NONE
   };

   struct unix_sys : public sys_base<unix_sys> {
      uint64_t page_size_impl() noexcept {
         static uint64_t pg_sz = sysconf(_SC_PAGESIZE);
         return pg_sz;
      }

      template <unix_prot... Protections>
      bool protect_impl(void* addr, uint64_t len) noexcept {
         return mprotect(addr, len, (static_cast<uint32_t>(Protections) | ...)) == 0;
      }
   };
} // namespace yard

#ifdef __x86_64__
#define YARD_DISPATCH_ASM asm("leaq 8(%%rsp), %%rsp; jmp 0xffffff; ud2;"::)
#else
#define YARD_DISPATCH_ASM asm("bl #0; ret;"::)
#endif

#define YARD_DISPATCH(ret, name, ...)         \
   __attribute__((naked, no_stack_protector)) \
   ret name(__VA_ARGS__) {                    \
      YARD_DISPATCH_ASM;                      \
   }
