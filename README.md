# minisdl_thread
JiaruiLi 2026.5.28

本项目从 **SDL 2.30.9** 抽出部分,保留完整公开 API,得到一个几十 KB 的小静态库。纯 C99 实现。

## 提供的 API

### 线程 (`SDL_thread.h`)
- `SDL_CreateThread` / `SDL_CreateThreadWithStackSize`
- `SDL_WaitThread` / `SDL_DetachThread`
- `SDL_GetThreadID` / `SDL_ThreadID` / `SDL_GetThreadName`
- `SDL_SetThreadPriority`
- `SDL_TLSCreate` / `SDL_TLSGet` / `SDL_TLSSet`

### 同步原语 (`SDL_mutex.h`)
- **互斥锁**:`SDL_CreateMutex` / `SDL_LockMutex` / `SDL_TryLockMutex` / `SDL_UnlockMutex` / `SDL_DestroyMutex`
- **信号量**:`SDL_CreateSemaphore` / `SDL_SemWait` / `SDL_SemTryWait` / `SDL_SemWaitTimeout` / `SDL_SemPost`
- **条件变量**:`SDL_CreateCond` / `SDL_CondWait` / `SDL_CondWaitTimeout` / `SDL_CondSignal` / `SDL_CondBroadcast`

### 原子 (`SDL_atomic.h`)
- `SDL_AtomicSet` / `SDL_AtomicGet` / `SDL_AtomicAdd` / `SDL_AtomicCAS`
- `SDL_SpinLock` / `SDL_AtomicLock` / `SDL_AtomicUnlock`
- 内存屏障(`SDL_MemoryBarrierAcquire` / `SDL_MemoryBarrierRelease`)

---

## 项目结构

```
minisdl_thread/
├── CMakeLists.txt
├── README.md
├── include/SDL/                # 对外头文件
│   ├── SDL_thread.h            # 来自 SDL2 原版
│   ├── SDL_mutex.h
│   ├── SDL_atomic.h
│   ├── SDL_config.h            # 自定义
│   └── ...(其他 SDL 头)
├── src/
│   ├── SDL_error.c             # SDL2 原版
│   ├── SDL_internal.h          # SDL2 原版
│   ├── SDL_stubs.c             # 自定义
│   ├── atomic/                 # SDL2 原版
│   │   ├── SDL_atomic.c
│   │   └── SDL_spinlock.c
│   ├── thread/                 # SDL2 原版
│   │   ├── SDL_thread.c
│   │   ├── SDL_thread_c.h
│   │   └── SDL_systhread.h
│   ├── thread/pthread/         # SDL2 原版
│   │   ├── SDL_systhread.c
│   │   ├── SDL_sysmutex.c
│   │   ├── SDL_syscond.c
│   │   ├── SDL_syssem.c
│   │   └── SDL_systls.c
│   ├── dynapi/SDL_dynapi.h     # 自写(空壳,禁用动态 API)
│   ├── core/linux/SDL_dbus.h   # 自写(空壳,跳过 dbus)
│   └── core/android/SDL_android.h  # 自写(JNI 占位)
└── examples/
    └── thread_test.c           # 验证 mutex/atomic 是否真在工作
```

---

## 测试构建

### Linux / WSL

```bash
mkdir build && cd build
cmake ..
make
./thread_test    # 验证锁和原子操作真的有效
```

预期输出:
```
safe   counter = 400000  OK         <- 加锁的计数器正确
atomic counter = 400000  OK         <- 原子操作正确
unsafe counter = ≈393000  (丢更新)  <- 反向证明锁确实在工作
```

### Android

安装 NDK，

```bash
export ANDROID_NDK=/path/to/ndk

mkdir build-android && cd build-android
cmake .. \
    -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
    -DANDROID_ABI=arm64-v8a \
    -DANDROID_PLATFORM=android-24
make
```

### macOS
未测试，但可能用到的命令：
```bash
mkdir build-mac && cd build-mac
cmake ..
make
```

### iOS
未测试，但可能用到的命令：
```bash
mkdir build-ios && cd build-ios
cmake .. -G Xcode -DCMAKE_SYSTEM_NAME=iOS
cmake --build . --config Release
```

---

## 使用示例
```cmake
cmake_minimum_required(VERSION 3.13)
project(my_app C)

add_subdirectory(minisdl_thread)        

add_executable(my_app app.c)
target_link_libraries(my_app PRIVATE minisdl_thread)
```

```c
#include "SDL_thread.h"
#include "SDL_mutex.h"
#include <stdio.h>

static SDL_mutex *mtx;
static int counter = 0;

static int worker(void *data) {
    for (int i = 0; i < 1000; i++) {
        SDL_LockMutex(mtx);
        counter++;
        SDL_UnlockMutex(mtx);
    }
    return 0;
}

int main(void) {
    mtx = SDL_CreateMutex();
    SDL_Thread *t1 = SDL_CreateThread(worker, "t1", NULL);
    SDL_Thread *t2 = SDL_CreateThread(worker, "t2", NULL);
    SDL_WaitThread(t1, NULL);
    SDL_WaitThread(t2, NULL);
    SDL_DestroyMutex(mtx);
    printf("counter = %d (expected 2000)\n", counter);
    return 0;
}
```
```bash
mkdir build && cd build
cmake .. && make
./my_app                  # 输出 n = 2000 (expect 2000)
```

---

### `SDL_stubs.c` 的作用

SDL 内部模块互有依赖:线程模块调用了日志、断言、Hint、内存分配等其他子系统的函数。我们没拷那些子系统,但 SDL_thread.c 等仍然引用它们的符号,会导致链接错误。

`SDL_stubs.c` 集中提供这些符号的最小实现:

| 类别 | 来自 SDL 的符号 | 本项目的处理 |
|------|----------------|--------------|
| 内存分配 | `SDL_malloc` / `SDL_calloc` / `SDL_realloc` / `SDL_free` | 直接转发 libc |
| 字符串/IO | `SDL_strcmp` / `SDL_strdup` / `SDL_strlcpy` / `SDL_strtoll` / `SDL_memset` / `SDL_vsnprintf` | 转发 libc(`SDL_strlcpy` 手写,因为 glibc 没有) |
| 断言 | `SDL_ReportAssertion` | 打印错误 + abort |
| 日志 | `SDL_LogDebug` / `SDL_LogGetPriority` | 输出到 stderr |
| Hint 系统 | `SDL_GetHint` / `SDL_GetHintBoolean` | 返回 NULL / 默认值 |
| 时延 | `SDL_Delay` | 转发 nanosleep |
| 初始化 | `SDL_InitMainThread` | no-op |
| Linux 优先级 | `SDL_LinuxSetThreadPriorityAndPolicy` | 简化为 no-op |
| Android JNI | `Android_JNI_SetupThread` | no-op(不接 Java 层) |

若未来你需要某项完整能力(如真正的 Hint 系统),从 SDL 源码拷对应模块进来替换 stub 即可。

### `SDL_config.h` 的改造

SDL 原版 `SDL_config.h` 由 CMake 自动生成,会开启所有子系统的开关。本项目手写了一个极简版,关闭所有与线程无关的子系统:

```c
#define SDL_RENDER_DISABLED     1
#define SDL_AUDIO_DISABLED      1
#define SDL_VIDEO_DISABLED      1
#define SDL_EVENTS_DISABLED     1
/* ... 等等 */

#define SDL_THREAD_PTHREAD      1
#define SDL_ATOMIC_DISABLED     0
#define HAVE_GCC_ATOMICS        1
```

### 几个"空壳头文件"

- `src/dynapi/SDL_dynapi.h`:SDL 有运行时 API 转发机制,我们用 `#define SDL_DYNAMIC_API 0` 完全禁用
- `src/core/linux/SDL_dbus.h`:Linux 上 SDL 通过 D-Bus 设置线程名,我们不需要,做成空头文件
- `src/core/android/SDL_android.h`:声明 `Android_JNI_SetupThread`,实现是 no-op

---

## 许可证
完整 SDL 版权声明保留在 `third_party_license/LICENSE.txt`。