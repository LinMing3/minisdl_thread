#include "SDL_thread.h"
#include "SDL_mutex.h"
#include "SDL_atomic.h"
#include <stdio.h>
#include <unistd.h>

#define NUM_THREADS 4
#define ITERS_PER_THREAD 100000

static SDL_mutex *g_mutex;
static SDL_atomic_t g_atomic_counter;
static int g_unsafe_counter = 0;    /* 故意不加锁,看会不会出 bug */
static int g_safe_counter = 0;      /* 加锁保护 */

static int worker(void *data) {
    int id = *(int*)data;
    for (int i = 0; i < ITERS_PER_THREAD; i++) {
        /* 1) 无锁的:大概率丢更新 */
        g_unsafe_counter++;

        /* 2) 加锁的:必须正确 */
        SDL_LockMutex(g_mutex);
        g_safe_counter++;
        SDL_UnlockMutex(g_mutex);

        /* 3) 原子的:也必须正确 */
        SDL_AtomicAdd(&g_atomic_counter, 1);
    }
    printf("[thread %d] done\n", id);
    return 0;
}

int main(void) {
    g_mutex = SDL_CreateMutex();
    SDL_AtomicSet(&g_atomic_counter, 0);

    SDL_Thread *threads[NUM_THREADS];
    int ids[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i;
        threads[i] = SDL_CreateThread(worker, "worker", &ids[i]);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        SDL_WaitThread(threads[i], NULL);
    }
    SDL_DestroyMutex(g_mutex);

    int expected = NUM_THREADS * ITERS_PER_THREAD;
    printf("\n--- Results (expected each = %d) ---\n", expected);
    printf("unsafe counter = %d  %s\n", g_unsafe_counter,
           g_unsafe_counter == expected ? "(意外没出 bug)" : "(丢更新,符合预期)");
    printf("safe   counter = %d  %s\n", g_safe_counter,
           g_safe_counter == expected ? "OK" : "FAIL");
    printf("atomic counter = %d  %s\n", SDL_AtomicGet(&g_atomic_counter),
           SDL_AtomicGet(&g_atomic_counter) == expected ? "OK" : "FAIL");
    return 0;
}