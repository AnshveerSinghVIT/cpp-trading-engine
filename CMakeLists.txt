cmake_minimum_required(VERSION 3.20)
project(TradingEngine)

set(CMAKE_CXX_STANDARD 20)

# 1. Find the libraries
find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(TradingEngine main.cpp
        Order.h
        OrderBook.h
        MarketData.h
        Wallet.h
        Secrets.h
)

# 2. Link them to your app
target_link_libraries(TradingEngine PRIVATE CURL::libcurl nlohmann_json::nlohmann_json)


