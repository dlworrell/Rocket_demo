# SPDX-FileCopyrightText: 2026 Donovan Worrell
# SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

cmake_minimum_required(VERSION 3.16)
project(rocket_native_demo C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(rocket_core
    c_core/rocket.c
    c_core/rocket_buffer.c
)

target_include_directories(rocket_core PUBLIC c_core)

add_executable(rocket_cli
    desktop_demo/main.c
)

target_link_libraries(rocket_cli PRIVATE rocket_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(rocket_buffer_test ../tests/rocket_buffer_test.c)
    target_link_libraries(rocket_buffer_test PRIVATE rocket_core)
    # The test uses assert, so keep it on in Release builds too.
    if(MSVC)
        target_compile_options(rocket_buffer_test PRIVATE /UNDEBUG)
    else()
        target_compile_options(rocket_buffer_test PRIVATE -UNDEBUG)
    endif()
    add_test(NAME rocket_buffer COMMAND rocket_buffer_test)

    find_package(Python3 COMPONENTS Interpreter)
    find_package(Java COMPONENTS Development Runtime)
    if(Python3_FOUND AND Java_FOUND)
        set(java_classes ${CMAKE_CURRENT_BINARY_DIR}/java)
        add_custom_command(
            OUTPUT ${java_classes}/rocketdemo/RocketDemo.class
            COMMAND ${Java_JAVAC_EXECUTABLE} -d ${java_classes}
                ${CMAKE_CURRENT_SOURCE_DIR}/../java/src/rocketdemo/RocketDemo.java
            DEPENDS ../java/src/rocketdemo/RocketDemo.java
        )
        add_custom_target(rocket_java ALL DEPENDS ${java_classes}/rocketdemo/RocketDemo.class)
        add_test(NAME rocket_parity
            COMMAND Python3::Interpreter ${CMAKE_CURRENT_SOURCE_DIR}/../tests/check_rocket.py
                $<TARGET_FILE:rocket_cli> ${java_classes} --java ${Java_JAVA_EXECUTABLE})
    else()
        message(WARNING "Python 3 or a JDK was not found, so the Java and C comparison will not run.")
    endif()
endif()
