cmake_minimum_required(VERSION 3.10)
project(HFT_Project CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native")

include_directories(include)

set(HFT_SOURCES
    src/MarketData.cpp
    src/OrderBook.cpp
    src/MatchingEngine.cpp
    src/OrderManager.cpp
    src/TradeLogger.cpp
)

add_executable(hft_app src/main.cpp ${HFT_SOURCES})
add_executable(test_latency test/test_latency.cpp ${HFT_SOURCES})

target_compile_options(hft_app     PRIVATE -Wall -Wextra)
target_compile_options(test_latency PRIVATE -Wall -Wextra)
