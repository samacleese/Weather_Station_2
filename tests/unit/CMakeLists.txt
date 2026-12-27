# CMakeLists.txt
# ABOUTME: Standalone CMake project for host-side unit tests using GoogleTest.
# ABOUTME: Build with: cmake -S tests/unit -B build-host && cmake --build build-host
cmake_minimum_required(VERSION 3.16)
project(WeatherStationTests CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest REQUIRED)

include(FetchContent)
FetchContent_Declare(
  ArduinoJson
  GIT_REPOSITORY https://github.com/bblanchon/ArduinoJson.git
  GIT_TAG        v6.21.6
)
FetchContent_MakeAvailable(ArduinoJson)

add_executable(unit_tests
    CACertsTest.cpp
    CurrentConditionsTest.cpp
    NetworkResultTest.cpp
    PrecipForecastTest.cpp
    BatteryMeterTest.cpp
    OTAManagerTest.cpp
    FirmwareInstallerTest.cpp
    UpdateConfirmationTest.cpp
    TextWrapTest.cpp
    ../../src/security/CACerts.cpp
    ../../src/network/CurrentConditions.cpp
    ../../src/network/PrecipForecast.cpp
    ../../src/display/BatteryMeter.cpp
    ../../src/display/TextWrap.cpp
    ../../src/ota/OTAManager.cpp
    ../../src/ota/FirmwareInstaller.cpp
    ../../src/ota/UpdateConfirmation.cpp
)

target_include_directories(unit_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../src
)

target_compile_definitions(unit_tests PRIVATE
    FIXTURE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fixtures"
)

target_link_libraries(unit_tests PRIVATE GTest::gtest_main ArduinoJson)

include(GoogleTest)
gtest_discover_tests(unit_tests)
