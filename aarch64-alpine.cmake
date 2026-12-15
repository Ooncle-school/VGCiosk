# for compiling alpine builds on wsl using musl--bleeding-edge-2026.08-1

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)

set(TOOLCHAIN_PATH "$ENV{HOME}/toolchains/aarch64--musl--bleeding-edge-2026.08-1/bin")
set(CMAKE_C_COMPILER "${TOOLCHAIN_PATH}/aarch64-buildroot-linux-musl-gcc")
set(CMAKE_CXX_COMPILER "${TOOLCHAIN_PATH}/aarch64-buildroot-linux-musl-g++")

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
add_link_options(-static-libstdc++ -static-libgcc)

add_link_options(-static)