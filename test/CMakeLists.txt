cmake_minimum_required(VERSION 3.20)
project(CEMatTests LANGUAGES CXX)

include(CTest)

set(CEMAT_TEST_CONFIGURATION "${CEMAT_TEST_CONFIGURATION}" CACHE STRING
    "Build configuration for single-configuration generators."
)
set_property(CACHE CEMAT_TEST_CONFIGURATION PROPERTY STRINGS Debug Release)

if(NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE "${CEMAT_TEST_CONFIGURATION}" CACHE STRING
        "Build type for single-configuration generators." FORCE
    )
endif()

add_subdirectory(
    "${CMAKE_CURRENT_SOURCE_DIR}/.."
    "${CMAKE_CURRENT_BINARY_DIR}/CEMat"
)

add_executable(CEMat_tests test.cpp)
target_link_libraries(CEMat_tests PRIVATE CEMat)

set(CEMAT_TEST_TARGETS CEMat CEMat_tests)

if(MSVC)
    foreach(target IN LISTS CEMAT_TEST_TARGETS)
        target_compile_options(${target} PRIVATE
            /W4
            /permissive-
            /arch:AVX2
            $<$<CONFIG:Debug>:/Zi>
            $<$<CONFIG:Debug>:/Od>
            $<$<CONFIG:Debug>:/fsanitize=address>
            $<$<CONFIG:Release>:/O2>
        )
        set_target_properties(${target} PROPERTIES
            MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
        )
    endforeach()
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(target IN LISTS CEMAT_TEST_TARGETS)
        target_compile_options(${target} PRIVATE
            $<$<CONFIG:Debug>:-g>
            $<$<CONFIG:Debug>:-O0>
            $<$<CONFIG:Debug>:-fno-omit-frame-pointer>
            $<$<CONFIG:Debug>:-fsanitize=address>
            $<$<CONFIG:Release>:-O2>
        )
        target_link_options(${target} PRIVATE
            $<$<CONFIG:Debug>:-fsanitize=address>
        )
    endforeach()
else()
    message(FATAL_ERROR
        "AddressSanitizer is only configured for MSVC, GNU, and Clang compilers."
    )
endif()

if(BUILD_TESTING)
    add_test(NAME CEMat_tests COMMAND CEMat_tests)

    if(MSVC)
        get_filename_component(CEMAT_ASAN_RUNTIME_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
        set(CEMAT_ASAN_TEST_PATH "PATH=${CEMAT_ASAN_RUNTIME_DIR}\\;$ENV{PATH}")
        set_tests_properties(CEMat_tests PROPERTIES
            ENVIRONMENT "$<$<CONFIG:Debug>:${CEMAT_ASAN_TEST_PATH}>"
        )

        add_custom_command(TARGET CEMat_tests POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E
                "$<IF:$<CONFIG:Debug>,copy_if_different,echo>"
                "${CEMAT_ASAN_RUNTIME_DIR}/clang_rt.asan_dynamic-x86_64.dll"
                "$<TARGET_FILE_DIR:CEMat_tests>"
        )
    endif()
endif()
