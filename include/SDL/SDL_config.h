//重新编写
#ifndef SDL_config_h_
#define SDL_config_h_

#include "SDL_platform.h"

/* === 关掉所有不要的子系统(避免被 SDL_internal.h 的 #error 拦住) === */
#define SDL_RENDER_DISABLED     1
#define SDL_AUDIO_DISABLED      1
#define SDL_VIDEO_DISABLED      1
#define SDL_EVENTS_DISABLED     1
#define SDL_JOYSTICK_DISABLED   1
#define SDL_HAPTIC_DISABLED     1
#define SDL_SENSOR_DISABLED     1
#define SDL_FILE_DISABLED       1
#define SDL_LOADSO_DISABLED     1
#define SDL_CPUINFO_DISABLED    1
#define SDL_TIMERS_DISABLED     1
#define SDL_LOCALE_DISABLED     1
#define SDL_MISC_DISABLED       1
#define SDL_POWER_DISABLED      1
#define SDL_FILESYSTEM_DISABLED 1
#define SDL_HIDAPI_DISABLED     1

/* === 我们要的:线程 + 原子 === */
#define SDL_THREAD_PTHREAD              1
#define SDL_THREAD_PTHREAD_RECURSIVE_MUTEX 1
#define SDL_ATOMIC_DISABLED 0

/* === 告诉 SDL 标准 libc 可用 === */
#define HAVE_LIBC           1
#define HAVE_STDIO_H        1
#define HAVE_STDLIB_H       1
#define HAVE_STDINT_H       1
#define HAVE_STDARG_H       1
#define HAVE_STRING_H       1
#define HAVE_INTTYPES_H     1
#define HAVE_CTYPE_H        1
#define HAVE_MATH_H         1
#define HAVE_MALLOC         1
#define HAVE_CALLOC         1
#define HAVE_REALLOC        1
#define HAVE_FREE           1
#define HAVE_MEMCPY         1
#define HAVE_MEMMOVE        1
#define HAVE_MEMSET         1
#define HAVE_MEMCMP         1
#define HAVE_STRLEN         1
#define HAVE_STRDUP         1
#define HAVE_STRCHR         1
#define HAVE_STRRCHR        1
#define HAVE_STRSTR         1
#define HAVE_STRCMP         1
#define HAVE_STRNCMP        1
#define HAVE_STRCASECMP     1
#define HAVE_SNPRINTF       1
#define HAVE_VSNPRINTF      1
#define HAVE_SETJMP         1
#define HAVE_NANOSLEEP      1
#define HAVE_CLOCK_GETTIME  1

/* GCC/Clang 内建原子(我们目标平台都支持) */
#define HAVE_GCC_ATOMICS    1

#endif /* SDL_config_h_ */
