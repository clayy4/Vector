cmake_minimum_required(VERSION 3.14)

project("Vector" CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Подключаем GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Основной исполняемый файл
add_executable(${PROJECT_NAME} "main.cpp" )

# Тестовый исполняемый файл
add_executable(gtests "vector_test.cpp")
target_link_libraries(gtests gtest gtest_main gmock)

# Включаем поддержку тестирования
enable_testing()
include(GoogleTest)
gtest_discover_tests(gtests)


# Настройки компилятора
if(CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang" OR
   CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR
   CMAKE_CXX_COMPILER_ID STREQUAL "G++")
  target_compile_options(${PROJECT_NAME} PRIVATE "-Wall" "-Weffc++" "-Wextra" "-Wpedantic")
  target_compile_options(gtests PRIVATE "-Wall" "-Weffc++" "-Wextra" "-Wpedantic")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  if(CMAKE_CXX_FLAGS MATCHES "/W[0-4]")
    string(REGEX REPLACE "/W[0-4]" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
  endif()
  target_compile_options(${PROJECT_NAME} PRIVATE "/W4" "/utf-8")
  target_compile_options(gtests PRIVATE "/W4" "/utf-8")
endif()