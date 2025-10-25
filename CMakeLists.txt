cmake_minimum_required(VERSION 2.8)
project(AntiCRC_CrcPatcher_C C)

set(SRC
    src/main.c
    src/patcher.c
    src/crc32.c
    src/gf2.c
    src/io.c
)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(AntiCRC_CrcPatcher_C ${SRC})

if(MINGW)
    target_link_libraries(AntiCRC_CrcPatcher_C -static -static-libgcc)
endif()

if(WIN32)
    target_link_libraries(AntiCRC_CrcPatcher_C user32)
endif()
