cmake_minimum_required(VERSION 3.13)
project(minisdl_thread C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(MINISDL_SOURCES
    src/SDL_error.c
    src/SDL_stubs.c
    src/atomic/SDL_atomic.c
    src/atomic/SDL_spinlock.c
    src/thread/SDL_thread.c
    src/thread/pthread/SDL_systhread.c
    src/thread/pthread/SDL_sysmutex.c
    src/thread/pthread/SDL_syscond.c
    src/thread/pthread/SDL_syssem.c
    src/thread/pthread/SDL_systls.c
)

add_library(minisdl_thread STATIC ${MINISDL_SOURCES})

target_include_directories(minisdl_thread
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/include/SDL
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
            ${CMAKE_CURRENT_SOURCE_DIR}/src/thread
            ${CMAKE_CURRENT_SOURCE_DIR}/src/thread/pthread
)

find_package(Threads REQUIRED)
target_link_libraries(minisdl_thread PUBLIC Threads::Threads)

# Android 需要 log 库
if(ANDROID)
    target_link_libraries(minisdl_thread PUBLIC log)
endif()

# 测试程序
add_executable(thread_test examples/thread_test.c)
target_link_libraries(thread_test PRIVATE minisdl_thread)