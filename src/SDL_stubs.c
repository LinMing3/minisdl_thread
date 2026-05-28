/* MINISDL: 把 SDL 内部 API 映射到 libc/pthread,避免拷一堆周边模块 */
#define _GNU_SOURCE
#include "SDL_stdinc.h"
#include "SDL_assert.h"
#include "SDL_log.h"
#include "SDL_hints.h"
#include "SDL_error.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>

/* === 内存全部转发 libc === */
void *SDL_malloc(size_t size)                    { return malloc(size); }
void *SDL_calloc(size_t n, size_t s)             { return calloc(n, s); }
void *SDL_realloc(void *p, size_t s)             { return realloc(p, s); }
void  SDL_free(void *p)                          { free(p); }
char *SDL_strdup(const char *s)                  { return strdup(s); }
void *SDL_memset(void *d, int c, size_t n)       { return memset(d, c, n); }
int   SDL_strcmp(const char *a, const char *b)   { return strcmp(a, b); }
Sint64 SDL_strtoll(const char *s, char **e, int b) { return (Sint64)strtoll(s, e, b); }

/* glibc 没有 strlcpy,手写一个 */
size_t SDL_strlcpy(char *dst, const char *src, size_t maxlen) {
    size_t srclen = strlen(src);
    if (maxlen > 0) {
        size_t len = (srclen < maxlen - 1) ? srclen : maxlen - 1;
        memcpy(dst, src, len);
        dst[len] = '\0';
    }
    return srclen;
}

int SDL_vsnprintf(char *text, size_t maxlen, const char *fmt, va_list ap) {
    return vsnprintf(text, maxlen, fmt, ap);
}

/* === Hints:不支持,返回默认值 === */
const char *SDL_GetHint(const char *name) { (void)name; return NULL; }
SDL_bool SDL_GetHintBoolean(const char *name, SDL_bool dft) { (void)name; return dft; }

/* === Log:打到 stderr === */
SDL_LogPriority SDL_LogGetPriority(int cat) { (void)cat; return SDL_LOG_PRIORITY_INFO; }
void SDL_LogDebug(int cat, const char *fmt, ...) {
    (void)cat;
    va_list ap; va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
}

/* === Assert:出错直接 abort === */
SDL_AssertState SDL_ReportAssertion(SDL_AssertData *data, const char *func,
                                    const char *file, int line) {
    fprintf(stderr, "Assertion failed: %s at %s:%d in %s\n",
            data && data->condition ? data->condition : "?",
            file, line, func ? func : "?");
    abort();
    return SDL_ASSERTION_ABORT;
}

/* === 其他杂项 === */
void SDL_Delay(Uint32 ms) {
    struct timespec ts;
    ts.tv_sec  = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
}

void SDL_InitMainThread(void) { /* no-op */ }

void SDL_GetOriginalMemoryFunctions(SDL_malloc_func *m, SDL_calloc_func *c,
                                    SDL_realloc_func *r, SDL_free_func *f) {
    if (m) *m = malloc;
    if (c) *c = calloc;
    if (r) *r = realloc;
    if (f) *f = free;
}

int SDL_LinuxSetThreadPriorityAndPolicy(Sint64 tid, int prio, int policy) {
    (void)tid; (void)prio; (void)policy;
    return 0;  /* 简化:不实际改优先级,直接说成功 */
}

/* === Android JNI:我们不接 Java 层,空实现 === */
#ifdef __ANDROID__
void Android_JNI_SetupThread(void) { /* no-op */ }
#endif