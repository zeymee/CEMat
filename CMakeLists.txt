cmake_minimum_required(VERSION 3.25)

project(CEMat VERSION 0.1.0 LANGUAGES CXX)

file(GLOB CEMAT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(CEMatTests
    test/test.cpp
    ${CEMAT_SOURCES}
)

target_include_directories(CEMatTests
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_compile_features(CEMatTests PRIVATE cxx_std_23)

if(MSVC)
    target_compile_options(CEMatTests PRIVATE
        /W4
        /permissive-
        /arch:AVX2
        $<$<CONFIG:Debug>:/Od>
        $<$<CONFIG:Debug>:/Zi>
        $<$<CONFIG:Release>:/O2>
    )
endif()

set_target_properties(CEMatTests PROPERTIES
    CXX_EXTENSIONS OFF
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL"
)
enable_testing()
add_test(NAME CEMatTests COMMAND CEMatTests)
