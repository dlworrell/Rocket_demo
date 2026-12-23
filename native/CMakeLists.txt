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
