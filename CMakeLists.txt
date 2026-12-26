cmake_minimum_required(VERSION 3.13)
project(solarcompress VERSION 1.1.0 LANGUAGES C)

option(BUILD_SHARED_LIBS "Build a shared library" OFF)
option(SOLARCOMPRESS_EXTRAS "Build the solar program, the examples and the tests" ON)

file(GLOB SC_SOURCES CONFIGURE_DEPENDS
  ${CMAKE_CURRENT_SOURCE_DIR}/src/*/*.c
  ${CMAKE_CURRENT_SOURCE_DIR}/src/*/*/*.c)
add_library(solarcompress ${SC_SOURCES})
add_library(solarcompress::solarcompress ALIAS solarcompress)
set_target_properties(solarcompress PROPERTIES
  C_STANDARD 99 C_EXTENSIONS OFF C_VISIBILITY_PRESET hidden
  POSITION_INDEPENDENT_CODE ON
  PUBLIC_HEADER include/solar_compress.h)
target_include_directories(solarcompress
  PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(BUILD_SHARED_LIBS)
  target_compile_definitions(solarcompress PUBLIC SC_SHARED PRIVATE SC_BUILD)
endif()
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(solarcompress PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
endif()

include(GNUInstallDirs)
install(TARGETS solarcompress
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  PUBLIC_HEADER DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

if(SOLARCOMPRESS_EXTRAS)
  file(GLOB SOLAR_SOURCES CONFIGURE_DEPENDS tools/solar/*.c)
  add_executable(solar ${SOLAR_SOURCES})
  target_link_libraries(solar PRIVATE solarcompress)
  install(TARGETS solar RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

  enable_testing()
  foreach(name solar formats blocks texts search images tool)
    set(dir ${CMAKE_CURRENT_BINARY_DIR}/run/${name})
    file(MAKE_DIRECTORY ${dir})
    add_executable(test_${name} tests/test_${name}.c tests/testing.c)
    target_include_directories(test_${name} PRIVATE tests)
    target_link_libraries(test_${name} PRIVATE solarcompress)
    set(arguments)
    if(name STREQUAL tool)
      set(arguments $<TARGET_FILE:solar>)
    endif()
    add_test(NAME ${name} COMMAND test_${name} ${arguments} WORKING_DIRECTORY ${dir})
  endforeach()
  add_subdirectory(examples)
endif()
