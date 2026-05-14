cmake_minimum_required(VERSION 3.10)
project(AbstractClassProject)

set(CMAKE_CXX_STANDARD 17)

# Підключення Google Test
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
# Для Windows: запобігання помилкам з вибором runtime бібліотек
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Створення бібліотеки з нашими класами (щоб не дублювати код)
add_library(MyClasses INTERFACE)
target_include_directories(MyClasses INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

# Основна програма
add_executable(main_app main.cpp)
target_link_libraries(main_app MyClasses)

# Модульні тести
add_executable(UnitTest UnitTest.cpp)
target_link_libraries(UnitTest MyClasses GTest::gtest_main)

# Додавання можливості запуску тестів через 'ctest'
include(GoogleTest)
gtest_discover_tests(UnitTest)