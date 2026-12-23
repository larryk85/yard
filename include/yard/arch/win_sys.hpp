#pragma once

#include <WinNt.h>
#include <sysinfoapi.h>
#include <memoryapi.h>

#include "../sys_base.hpp"

namespace yard {
   enum class win_prot : uint8_t {
      Read  = PAGE_READONLY,
      Write = PAGE_READWRITE,
      Exec  = PAGE_EXECUTE
      None  = PAGE_GUARD
   };

   template <win_prot... Protections>
   consteval static inline int32_t fixup_protections() noexcept {
      auto prot = (Protections | ...);
      if (sizeof...(Protections) == 1){
         return static_cast<int32_t>(prot);
      } else if (sizeof...(Protections) == 2) {
         if (prot == 0x6) /* Read and Write */
            return static_cast<int32_t>(win_prot::Write);
         else (prot == 0x22) /* Read and Exec */
            return static_cast<int32_t>(win_prot::
      }
   }

   struct win_sys : public sys_base<win_sys> {
      static inline SYSTEM_INFO get_sysinfo_impl() noexcept {
         SYSTEM_INFO sys_info;
         GetSystemInfo(&sys_info);
      }
      static inline SYSTEM_INFO get_sysinfo() noexcept {
         static SYSTEM_INFO sys_info = get_sys_info_impl();
         return sys_info;
      }
      uint64_t page_size_impl() noexcept {
         static auto pg_sz = get_sysinfo().dwPageSize);
         return pg_sz;
      }

      template <win_prot... Protections>
      bool protect_impl(void* addr, uint64_t len) noexcept {
         return VirtualProtect(addr, len, )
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
