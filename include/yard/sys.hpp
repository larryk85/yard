#pragma once

#if defined(__unix__) || defined(__APPLE__) || defined(__linux__) || defined(BSD)
   #include "./arch/unix_sys.hpp"
   namespace yard {using sys = unix_sys; using prot_t = unix_prot;}
#elif defined(__MINGW32__) || defined(__MINGW64__)
   #include "./arch/mingw_sys.hpp"
   namespace yard {using sys = mingw_sys; using prot_t = mingw_prot;}
#elif defined(_WIN32) || defined(_WIN64)
   #include "./arch/win_sys.hpp"
   namespace yard {using sys = win_sys; using prot_t = win_prot;}
#endif

/**
 * For the interface look at `sys_info_base.hpp`
 *  conceptually the type follows this API
 *  struct sys_info {
 *    inline uint64_t page_size() noexcept;
 *  };
 */