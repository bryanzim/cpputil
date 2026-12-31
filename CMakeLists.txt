cmake_minimum_required(VERSION 3.24)

# CPPUTIL_BUILD_ALL configures four inner builds (MSVC and Clang, x86 and x64).
# Each inner build includes this file again with CPPUTIL_BUILD_ALL left OFF.
option(CPPUTIL_BUILD_ALL "Build x86 and x64 cpputil with both MSVC and Clang" OFF)

if(CPPUTIL_BUILD_ALL)
	project(dechamps_cpputil LANGUAGES NONE)
	include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/MatrixBuild.cmake")
	return()
endif()

project(dechamps_cpputil LANGUAGES C CXX)

if(NOT WIN32)
	message(FATAL_ERROR "dechamps_cpputil builds on Windows.")
endif()

if(NOT MSVC)
	message(FATAL_ERROR
		"dechamps_cpputil builds with MSVC or clang-cl (the Visual Studio ClangCL toolset). "
		"Configure with the Visual Studio generator, or pass -T ClangCL for Clang.")
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4 AND NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
	message(FATAL_ERROR "dechamps_cpputil builds for x86 and x64 only.")
endif()

# /std:c++latest and /std:clatest are the newest modes MSVC and this clang-cl share.
# Named /std:c++23 is ignored by clang-cl 22, and MSVC has no /std:c23 or /std:c++26.
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_EXTENSIONS OFF)

# clang-cl does not implement MSVC /analyze.
# /wd4458 and /wd4456 suppress shadowing warnings from lambdas that intentionally
# reuse the name of the variable they initialize.
set(_common_warning_options /WX /W4)
if(NOT (CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC"))
	list(APPEND _common_warning_options /analyze)
endif()
add_compile_options(
	${_common_warning_options}
	$<$<COMPILE_LANGUAGE:C>:/std:clatest>
	$<$<COMPILE_LANGUAGE:CXX>:/std:c++latest>
	$<$<COMPILE_LANGUAGE:CXX>:/Zc:__cplusplus>
	$<$<COMPILE_LANGUAGE:CXX>:/permissive->
	$<$<COMPILE_LANGUAGE:CXX>:/wd4458>
	$<$<COMPILE_LANGUAGE:CXX>:/wd4456>
)

message(STATUS "dechamps_cpputil C standard: /std:clatest")
message(STATUS "dechamps_cpputil C++ standard: /std:c++latest")

include(TestBigEndian)
TEST_BIG_ENDIAN(DECHAMPS_CPPUTIL_BIG_ENDIAN)
configure_file("${CMAKE_CURRENT_LIST_DIR}/endian.in.h" endian.h)
add_library(endian INTERFACE)
target_include_directories(endian
	INTERFACE "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>"
	INTERFACE "$<INSTALL_INTERFACE:include>"
)

add_library(exception STATIC exception.cpp)
target_include_directories(exception INTERFACE "$<INSTALL_INTERFACE:include>")

add_library(find INTERFACE)
target_include_directories(find INTERFACE "$<INSTALL_INTERFACE:include>")

add_library(string INTERFACE)
target_include_directories(string INTERFACE "$<INSTALL_INTERFACE:include>")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/endian.h" exception.h find.h string.h DESTINATION include/dechamps_cpputil)
install(TARGETS endian exception find string EXPORT dechamps_cpputil-config)
install(EXPORT dechamps_cpputil-config NAMESPACE dechamps_cpputil:: DESTINATION lib/cmake/dechamps_cpputil)
