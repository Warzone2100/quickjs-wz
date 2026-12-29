cmake_minimum_required(VERSION 3.10...3.31)
project (quickjs-wz C CXX)

if(${CMAKE_VERSION} VERSION_LESS 3.12)
	cmake_policy(VERSION ${CMAKE_MAJOR_VERSION}.${CMAKE_MINOR_VERSION})
endif()

##################
# NOTES:
# This is a WZ-specific QuickJS CMake build config

set(CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")

##################
# QuickJS library

message(STATUS "QuickJS Library: Begin")

set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_C_STANDARD 11)

set(QUICKJS_HEADERS
	quickjs/cutils.h
	quickjs/dtoa.h
	quickjs/libregexp.h
	quickjs/libunicode.h
	quickjs/list.h
	quickjs/quickjs.h
	# extensions
	quickjs-wz-extensions/quickjs-debugger.h
	quickjs-wz-extensions/quickjs-limitedcontext.h
	quickjs-wz-extensions/quickjs-objectlayout.h
	quickjs-wz-extensions/quickjs-serialization.h
	# detmath
	detmath/detmath.h
	detmath/shim/src/base/base-export.h
	detmath/shim/src/base/build_config.h
	detmath/shim/src/base/macros.h
	detmath/shim/src/base/overflowing-math.h
	detmath/v8/src/base/ieee754.h
)

set(QUICKJS_SOURCES
	quickjs/cutils.c
	quickjs/dtoa.c
	quickjs/libregexp.c
	quickjs/libunicode.c
	quickjs/quickjs.c
	# extensions
	# INCLUDED DIRECTLY IN QUICKJS.C: quickjs-wz-extensions/quickjs-debugger.c
	# INCLUDED DIRECTLY IN QUICKJS.C: quickjs-wz-extensions/quickjs-limitedcontext.c
	# INCLUDED DIRECTLY IN QUICKJS.C: quickjs-wz-extensions/quickjs-objectlayout.c
	# INCLUDED DIRECTLY IN QUICKJS.C: quickjs-wz-extensions/quickjs-serialization.c
	# detmath
	detmath/detmath.cpp
	detmath/v8/src/base/ieee754.cc
)

list(APPEND qjs_defines _GNU_SOURCE)
list(APPEND qjs_defines QJS_DISABLE_ATOMICS)
if(WIN32)
	list(APPEND qjs_defines WIN32_LEAN_AND_MEAN _WIN32_WINNT=0x0601)
endif()

file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/quickjs/VERSION.txt" QUICKJS_VERSION_STR)
list(APPEND qjs_defines CONFIG_VERSION="${QUICKJS_VERSION_STR}")

include(CheckIncludeFiles)
CHECK_INCLUDE_FILES("sys/time.h" HAVE_SYS_TIME_H LANGUAGE C)
include(CheckSymbolExists)
check_symbol_exists(bswap16 "stdlib.h" HAVE_BSWAP16)
check_symbol_exists(bswap32 "stdlib.h" HAVE_BSWAP32)
check_symbol_exists(bswap64 "stdlib.h" HAVE_BSWAP64)

add_library(qjs STATIC ${QUICKJS_HEADERS} ${QUICKJS_SOURCES})
target_compile_definitions(qjs PRIVATE ${qjs_defines})
target_include_directories(qjs PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/quickjs
	${CMAKE_CURRENT_SOURCE_DIR}/quickjs-wz-extensions
)
target_include_directories(qjs PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/detmath
	${CMAKE_CURRENT_SOURCE_DIR}/detmath/shim
	${CMAKE_CURRENT_SOURCE_DIR}/detmath/v8
)
set_target_properties(qjs PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
if(NOT MSVC)
	# GCC has no pragma for this (see detmath/shim/src/base/build_config.h)
	set_source_files_properties(detmath/detmath.cpp detmath/v8/src/base/ieee754.cc PROPERTIES COMPILE_FLAGS "-ffp-contract=off")
endif()

set(CMAKE_THREAD_PREFER_PTHREAD TRUE)
set(THREADS_PREFER_PTHREAD_FLAG TRUE)
find_package(Threads REQUIRED)
target_link_libraries(qjs PRIVATE Threads::Threads)

include(CheckLibraryExists)
check_library_exists(m pow "" QJS_HAVE_LIBM)
if(QJS_HAVE_LIBM)
	target_link_libraries(qjs PRIVATE m)
endif()

if(HAVE_SYS_TIME_H)
	target_compile_definitions(qjs PRIVATE QUICKJS_HAVE_SYS_TIME_H)
endif()

if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
	# GCC 9.3.0+ has been tested to be fine at -O2
	if((CMAKE_C_COMPILER_VERSION VERSION_LESS 9.3) AND (CMAKE_C_COMPILER_VERSION VERSION_GREATER 7.0))
		# Avoid SEGFAULT with earlier GCC and fcode-hoisting
		message(STATUS "QuickJS: Using -fno-code-hoisting (${CMAKE_C_COMPILER_ID} ${CMAKE_C_COMPILER_VERSION})")
		target_compile_options(qjs PRIVATE -fno-code-hoisting)
	endif()
endif()

# Alias the "qjs" library name to the previous library name that WZ used
add_library(quickjs ALIAS qjs)

include(CheckCCompilerFlag)

macro(xcheck_add_c_compiler_flag FLAG)
	string(REPLACE "-" "" FLAG_NO_HYPHEN ${FLAG})
	check_c_compiler_flag(${FLAG} QJS_C_COMPILER_SUPPORTS_${FLAG_NO_HYPHEN})
	if(QJS_C_COMPILER_SUPPORTS_${FLAG_NO_HYPHEN})
		target_compile_options(qjs PRIVATE ${FLAG})
	endif()
endmacro()

xcheck_add_c_compiler_flag(-Wall)
xcheck_add_c_compiler_flag(-Wformat=2)
xcheck_add_c_compiler_flag(-funsigned-char)

if(MSVC)
	# Disable some warnings for QuickJS

	xcheck_add_c_compiler_flag(/wd4018) # -Wno-sign-conversion
	xcheck_add_c_compiler_flag(/wd4061) # -Wno-implicit-fallthrough
	xcheck_add_c_compiler_flag(/wd4100) # -Wno-unused-parameter
	xcheck_add_c_compiler_flag(/wd4200) # -Wno-zero-length-array
	xcheck_add_c_compiler_flag(/wd4242) # -Wno-shorten-64-to-32
	xcheck_add_c_compiler_flag(/wd4244) # -Wno-shorten-64-to-32
	xcheck_add_c_compiler_flag(/wd4245) # -Wno-sign-compare
	xcheck_add_c_compiler_flag(/wd4267) # -Wno-shorten-64-to-32
	xcheck_add_c_compiler_flag(/wd4388) # -Wno-sign-compare
	xcheck_add_c_compiler_flag(/wd4389) # -Wno-sign-compare
	xcheck_add_c_compiler_flag(/wd4456) # Hides previous local declaration
	xcheck_add_c_compiler_flag(/wd4457) # Hides function parameter
	xcheck_add_c_compiler_flag(/wd4710) # Function not inlined
	xcheck_add_c_compiler_flag(/wd4711) # Function was inlined
	xcheck_add_c_compiler_flag(/wd4820) # Padding added after construct
	xcheck_add_c_compiler_flag(/wd4996) # -Wdeprecated-declarations
	xcheck_add_c_compiler_flag(/wd5045) # Compiler will insert Spectre mitigation for memory load if /Qspectre switch specified

	xcheck_add_c_compiler_flag(/wd4115) # warning C4115: named type definition in parentheses
	xcheck_add_c_compiler_flag(/wd4127) # warning C4127: conditional expression is constant
	xcheck_add_c_compiler_flag(/wd4132) # warning C4132: const object should be initialized
	xcheck_add_c_compiler_flag(/wd4146) # warning C4146: unary minus operator applied to unsigned type, result still unsigned
	xcheck_add_c_compiler_flag(/wd4295) # warning C4295: 'digits': array is too small to include a terminating null character
	xcheck_add_c_compiler_flag(/wd4456) # warning C4456: declaration of 'var' hides previous local declaration
	xcheck_add_c_compiler_flag(/wd4457) # warning C4457: declaration of 'var' hides function parameter

	# warning C4464: relative include path contains '..'
	# (caused by the WZ extension includes at the end of quickjs.c)
	xcheck_add_c_compiler_flag(/wd4464)

	xcheck_add_c_compiler_flag(/wd4702) # warning C4702: unreachable code
	xcheck_add_c_compiler_flag(/wd4334) # warning C4334: 'operator' : result of 32-bit shift implicitly converted to 64 bits (was 64-bit shift intended?)
else()
	# Disable some warnings from QuickJS

	xcheck_add_c_compiler_flag(-Wno-implicit-fallthrough)
	xcheck_add_c_compiler_flag(-Wno-sign-compare)
	xcheck_add_c_compiler_flag(-Wno-missing-field-initializers)
	xcheck_add_c_compiler_flag(-Wno-unused-parameter)
	xcheck_add_c_compiler_flag(-Wno-unused-result)
	xcheck_add_c_compiler_flag(-Wno-stringop-truncation)
	xcheck_add_c_compiler_flag(-Wno-array-bounds)

	xcheck_add_c_compiler_flag(-Wno-cast-align) # -Wcast-align (GCC 3.4+, Clang 3.2+)
	xcheck_add_c_compiler_flag(-Wno-shadow) # -Wshadow (GCC 3.4+, Clang 3.2+)
	xcheck_add_c_compiler_flag(-Wno-implicit-int-float-conversion) # -Wimplicit-int-float-conversion (Clang)
	xcheck_add_c_compiler_flag(-Wno-implicit-const-int-float-conversion) # -Wimplicit-const-int-float-conversion (Clang)
	xcheck_add_c_compiler_flag(-Wno-unused-variable)
	xcheck_add_c_compiler_flag(-Wno-unused-but-set-variable)
	xcheck_add_c_compiler_flag(-Wno-conditional-uninitialized)
	xcheck_add_c_compiler_flag(-Wno-comma)
	xcheck_add_c_compiler_flag(-Wno-assign-enum)
	xcheck_add_c_compiler_flag(-Wno-maybe-uninitialized)

	# -Wmacro-redefined (for Mingw builds) # Only possibly needed if using quickjs-ng CMake configuration directly?
	# xcheck_add_c_compiler_flag(-Wno-macro-redefined)
endif()

message(STATUS "QuickJS Library: End")

##################
# Tests
# (default ON only when quickjs-wz is the top-level project, i.e. not when included by WZ via add_subdirectory)

if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
	set(_qjs_wz_build_tests_default ON)
else()
	set(_qjs_wz_build_tests_default OFF)
endif()
option(QUICKJS_WZ_BUILD_TESTS "Build the quickjs-wz tests" ${_qjs_wz_build_tests_default})

if(QUICKJS_WZ_BUILD_TESTS)
	enable_testing()
	add_subdirectory(tests)
endif()
