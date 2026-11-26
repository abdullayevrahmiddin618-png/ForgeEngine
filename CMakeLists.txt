cmake_minimum_required(VERSION 3.20)
project(ForgeEngine VERSION 0.1.0 LANGUAGES CXX)

# C++20 standarti
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Chiqish fayllarini bitta papkaga yig'ish
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Loyiha modullari
add_subdirectory(Engine)
add_subdirectory(Sandbox)
add_subdirectory(Runtime)
