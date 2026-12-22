macro( add_test name )
   add_executable( ${name} ${name}.cpp )
   target_link_libraries( ${name} PRIVATE yard::yard Catch2::Catch2WithMain )
   #target_compile_definitions( ${name} INTERFACE __AVX2__=1)
   catch_discover_tests( ${name} )
endmacro()


add_test(bitset_tests)