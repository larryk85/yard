include(CheckCXXSourceRuns)
include(CMakePushCheckState)

###########################################################################################################################################
## check_for_feature `NM`: Used to name the feature
##                   `MSVC_FLAGS`: Flags needed for MSVC compiler
##                   `GCC_FLAGS` : Flags needed for gcc/clang compiler
##                   `SRC_CHECK` : String of code to compile and test against
##                   `FEATURE`   : The variable to hold if the variable
###########################################################################################################################################
function(check_for_feature NM MSVC_FLAGS GCC_FLAGS SRC_CHECK FEATURE)
   cmake_push_check_state(RESET)
   set(PRIOR_CMAKE_REQUIRED_FLAGS "${CMAKE_REQUIRED_FLAGS}")
   if(MSVC)
      set(CMAKE_REQUIRED_FLAGS "${MSVC_FLAGS}")
   elif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
      set(CMAKE_REQUIRED_FLAGS "${GCC_FLAGS}")
   endif()
   check_cxx_source_runs("${SRC_CHECK}" ${FEATURE})
   cmake_pop_check_state()
   set(CMAKE_REQUIRED_FLAGS "${PRIOR_CMAKE_REQUIRED_FLAGS}")
   if(FEATURE)
      set(status "X")
   else()
      set(status " ")
   endif()

   message(STATUS "Feature ${NM} : [${status}]")
   set(BANDGAP_HAS_${NM} ${FEATURE} PARENT_SCOPE)
   #set(${FEATURE} "${FEATURE}" PARENT_SCOPE)
endfunction()

###########################################################################################################################################
## Check for AVX2
###########################################################################################################################################
check_for_feature(AVX2 "/arch:AVX2" "-mavx2"
   " #include <immintrin.h>
   int main() {
      __m256i a = _mm256_set1_epi32(1);
      __m256i b = _mm256_add_epi32(a, a);
      return _mm256_extract_epi32(b, 0) == 2 ? 0 : 1;
   }"
 BANDGAP_HAS_AVX2)
