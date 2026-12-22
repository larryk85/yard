#####################################################################
# Finds and checks for the version of AVX hardware support
#
#   find_package(AVX [major[.minor]] [EXACT] [QUIET|REQUIRED])
#   1.0 for AVX support
#   2.0 for AVX2 support
#
#   If AVX support exists, it will populate:
#    AVX_FOUND   : whether the requested AVX version is available
#    AVX_VERSION : the highest detected AVX version
#    AVX_FLAGS   : compiler options needed for the detected version
#####################################################################

include(CheckCXXSourceRuns)
include(CMakePushCheckState)
include(FindPackageHandleStandardArgs)

set(AVX_FOUND FALSE)
set(AVX_FLAGS "")
unset(AVX_VERSION)

function(_avx_check flag define source result)
   cmake_push_check_state()
   set(CMAKE_REQUIRED_FLAGS "${CMAKE_REQUIRED_FLAGS} ${flag} ${define}")
   check_cxx_source_runs("${source}" "${result}")
   cmake_pop_check_state()
   set("${result}" "${${result}}" PARENT_SCOPE)
endfunction()

set(_AVX_SOURCE [=[
#include <immintrin.h>
int main() {
   const __m256 a = _mm256_set1_ps(1.0f);
   const __m256 b = _mm256_set1_ps(2.0f);
   volatile float result = _mm_cvtss_f32(
      _mm256_castps256_ps128(_mm256_add_ps(a, b)));
   return result == 3.0f ? 0 : 1;
}
]=])

set(_AVX2_SOURCE [=[
#include <immintrin.h>
int main() {
   const __m256i a = _mm256_set1_epi32(-1);
   const __m256i result = _mm256_abs_epi32(a);
   volatile int value = _mm256_extract_epi32(result, 0);
   return value == 1 ? 0 : 1;
}
]=])

if(MSVC)
   set(_AVX_FLAG "/arch:AVX")
   set(_AVX2_FLAG "/arch:AVX2")
   set(_AVX_DEFINE "/DBANDGAP_AVX")
   set(_AVX2_DEFINE "/DBANDGAP_AVX2")
else()
   set(_AVX_FLAG "-mavx")
   set(_AVX2_FLAG "-mavx2")
   set(_AVX_DEFINE "-DBANDGAP_AVX")
   set(_AVX2_DEFINE "-DBANDGAP_AVX2")
endif()

if(AVX_FIND_VERSION_EXACT)
   if(AVX_FIND_VERSION VERSION_EQUAL "2.0")
      _avx_check("${_AVX2_FLAG}" "${_AVX2_DEFINE}"
         "${_AVX2_SOURCE}" _AVX_DETECTED_AVX2)
   elseif(AVX_FIND_VERSION VERSION_EQUAL "1.0")
      _avx_check("${_AVX_FLAG}" "${_AVX_DEFINE}"
         "${_AVX_SOURCE}" _AVX_DETECTED_AVX)
   endif()
else()
   if(NOT DEFINED AVX_FIND_VERSION OR AVX_FIND_VERSION STREQUAL ""
      OR NOT AVX_FIND_VERSION VERSION_GREATER "2.0")
      _avx_check("${_AVX2_FLAG}" "${_AVX2_DEFINE}"
         "${_AVX2_SOURCE}" _AVX_DETECTED_AVX2)
   endif()
   if(NOT DEFINED AVX_FIND_VERSION OR AVX_FIND_VERSION STREQUAL ""
      OR NOT AVX_FIND_VERSION VERSION_GREATER "1.0")
      _avx_check("${_AVX_FLAG}" "${_AVX_DEFINE}"
         "${_AVX_SOURCE}" _AVX_DETECTED_AVX)
   endif()
endif()

if(AVX_FIND_VERSION_EXACT)
   if(AVX_FIND_VERSION VERSION_EQUAL "2.0" AND _AVX_DETECTED_AVX2)
      set(AVX_VERSION "2.0")
      set(AVX_FLAGS "${_AVX2_FLAG};${_AVX2_DEFINE}")
      set(AVX_FOUND TRUE)
   elseif(AVX_FIND_VERSION VERSION_EQUAL "1.0" AND _AVX_DETECTED_AVX)
      set(AVX_VERSION "1.0")
      set(AVX_FLAGS "${_AVX_FLAG};${_AVX_DEFINE}")
      set(AVX_FOUND TRUE)
   endif()
elseif(_AVX_DETECTED_AVX2)
   set(AVX_VERSION "2.0")
   set(AVX_FLAGS "${_AVX2_FLAG};${_AVX2_DEFINE}")
   set(AVX_FOUND TRUE)
elseif(_AVX_DETECTED_AVX)
   set(AVX_VERSION "1.0")
   set(AVX_FLAGS "${_AVX_FLAG};${_AVX_DEFINE}")
   set(AVX_FOUND TRUE)
endif()

find_package_handle_standard_args(AVX
   REQUIRED_VARS AVX_FOUND
   VERSION_VAR AVX_VERSION)
