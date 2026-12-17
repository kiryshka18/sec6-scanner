cmake_minimum_required(VERSION 3.14) 
project(sec6_scanner LANGUAGES CXX) 
set(CMAKE_CXX_STANDARD 17) 
set(CMAKE_CXX_STANDARD_REQUIRED ON) 

include(FetchContent) 

FetchContent_Declare(googletest 
  GIT_REPOSITORY https://github.com/google/googletest 
  GIT_TAG release-1.12.1)
FetchContent_MakeAvailable(googletest) 

FetchContent_Declare(json
  GIT_REPOSITORY https://github.com/nlohmann/json
  GIT_TAG v3.11.3)
FetchContent_MakeAvailable(json)

add_library(scanner_core 
  src/Lexer.cpp
  src/RuleRepository.cpp
  src/FunctionCallDetector.cpp
  src/FileWalker.cpp
  src/Reporter.cpp
)
target_include_directories(scanner_core PUBLIC include) 
target_link_libraries(scanner_core PUBLIC nlohmann_json::nlohmann_json)

add_executable(sec6-scanner src/main.cpp) 
target_link_libraries(sec6-scanner PRIVATE scanner_core)

enable_testing()

add_executable(unit_tests
  tests/test_lexer.cpp
  tests/test_detector.cpp
  tests/test_repository.cpp
)

target_link_libraries(unit_tests PRIVATE scanner_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)
