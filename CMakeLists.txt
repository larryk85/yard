cmake_minimum_required(VERSION 3.18)

project(yard VERSION 1.0.0.0)

########################################################################
##                Define standard and base options                    ##
########################################################################
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

########################################################################
##             Define configuration options for yard               ##
########################################################################
include(CMakeDependentOption)
option(YARD_ENABLE_TESTS    "Enable building of unit tests" ON)
option(YARD_ENABLE_AVX2     "Enable building with AVX2 support" OFF)
option(YARD_ENABLE_DOCS     "Enable creation of the documentation" ON)
option(YARD_ENABLE_INSTALL  "Enable installation" ON)
option(YARD_ENABLE_PEDANTIC "Enable pedantic warnings" OFF)

########################################################################
##              Define and the main library of yard                ##
########################################################################
message( STATUS "${PROJECT_NAME} v${PROJECT_VERSION}..." )
add_library(yard INTERFACE)

########################################################################
##            Define and setup dependencies for yard               ##
########################################################################
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
#include(check_build_environ)
#find_package(AVX 2 EXACT REQUIRED)

########################################################################
##             Setup the VERSION information for yard              ##
########################################################################
target_compile_definitions(yard INTERFACE
   YARD_VERSION_STRING="${PROJECT_VERSION}"
   YARD_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
   YARD_VERSION_MINOR=${PROJECT_VERSION_MINOR}
   YARD_VERSION_PATCH=${PROJECT_VERSION_PATCH}
   YARD_VERSION_TWEAK=${PROJECT_VERSION_TWEAK}
)

target_include_directories(yard INTERFACE
   $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
   $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>
   $<INSTALL_INTERFACE:include>)

if(yard_ENABLE_PEDANTIC)
   target_compile_options(yard INTERFACE
      $<$<CXX_COMPILER_ID:GNU>:-Wall -Wextra -Wpedantic -Werror>
      $<$<CXX_COMPILER_ID:Clang>:-Wall -Wextra -Wpedantic -Werror>)
endif()

target_compile_options(yard INTERFACE
   $<$<CXX_COMPILER_ID:MSVC>:/Zc:preprocessor>)


if (YARD_ENABLE_AVX2 AND AVX_FOUND)
   message(STATUS "Building ${PROJECT_NAME} with AVX2 support")
   target_compile_options(yard INTERFACE ${AVX_FLAGS})
endif()

target_compile_definitions(yard INTERFACE
   $<$<CONFIG:Debug>:yard_DEBUG>
   $<$<CONFIG:Release>:yard_RELEASE>
   $<$<CONFIG:RelWithDebInfo>:yard_RELWITHDEBINFO>
   $<$<CONFIG:MinSizeRel>:yard_MINSIZEREL>)

add_library(yard::yard ALIAS yard)

########################################################################
##                   Setup testing for yard                        ##
########################################################################
include(FetchContent)
if(YARD_ENABLE_TESTS)
   FetchContent_Declare(
      Catch2
      GIT_REPOSITORY https://github.com/catchorg/Catch2
      GIT_TAG v3.6.0
   )

   FetchContent_GetProperties(Catch2)
   if (NOT Catch2_POPULATED)
      FetchContent_MakeAvailable(Catch2)
      list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/contrib")
   endif()

   include(CTest)
   include(Catch)

   enable_testing()
   add_subdirectory(tests)
endif()

########################################################################
##                 Setup documentation for yard                    ##
########################################################################
if(YARD_ENABLE_DOCS)
   #yard_generate_doxygen_docs()
endif()



########################################################################
##                 Setup installation for yard                     ##
########################################################################
if(YARD_ENABLE_INSTALL)
   set(yard_INCLUDE_DIRS ${CMAKE_INSTALL_INCLUDEDIR})
   configure_package_config_file(cmake/yard-config.cmake.in
      ${CMAKE_CURRENT_BINARY_DIR}/yard-config.cmake
      INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/yard
      PATH_VARS yard_INCLUDE_DIRS
   )
   write_basic_package_version_file(
      ${CMAKE_CURRENT_BINARY_DIR}/yard-config-version.cmake
      VERSION ${PROJECT_VERSION}
      COMPATIBILITY SameMajorVersion
   )

   install(TARGETS yard
           EXPORT yard-targets
           INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
   )
   install(EXPORT yard-targets
      NAMESPACE yard::
      DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/yard
   )
   install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/
           DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
   )
   install(FILES ${CMAKE_CURRENT_BINARY_DIR}/yard-config.cmake
                 ${CMAKE_CURRENT_BINARY_DIR}/yard-config-version.cmake
                 DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/yard
   )
endif()

########################################################################
##                    Setup packaging for yard                     ##
########################################################################
set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_FILE_NAME "${PROJECT_NAME}-${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Small and fast regular expression library")
set(CPACK_PACKAGE_VENDOR "Bucky Kittinger © 2026")
set(CPACK_PACKAGE_CONTACT "larrykittinger@gmail.com")
set(CPACK_PACKAGE_MAINTAINER "Bucky Kittinger <${CPACK_PACKAGE_CONTACT}>")
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_README "${CMAKE_CURRENT_SOURCE_DIR}/README.md")
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
include(CPack)
message(STATUS "Components to pack: ${CPACK_COMPONENTS_ALL}")