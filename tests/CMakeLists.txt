# led-lab/tests/CMakeLists.txt

# 1) GoogleTest'i indir ve projeye dahil et
include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)   # Visual Studio icin gerekli
FetchContent_MakeAvailable(googletest)

# 2) Test programi
add_executable(blinker_tests
    BlinkerTests.cpp)

# 3) #include klasorleri: core ve bu klasor (FakeLed.h)
target_include_directories(blinker_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR})

# 4) GoogleTest'e bagla (hazir main() buradan gelir)
target_link_libraries(blinker_tests PRIVATE GTest::gtest_main)

# 5) Testleri Test Explorer'a ve ctest'e tanit
include(GoogleTest)
gtest_discover_tests(blinker_tests)
