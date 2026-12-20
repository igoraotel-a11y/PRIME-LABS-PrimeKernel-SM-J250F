/* Prime Kernel legacy adapter for 3.18. */
#ifndef _PRIME_KSU_STATIC_KEY_H
#define _PRIME_KSU_STATIC_KEY_H
#include <linux/jump_label.h>
#include <linux/mutex.h>
struct static_key_true { struct static_key key; };
struct static_key_false { struct static_key key; };
#define DEFINE_STATIC_KEY_TRUE(n) struct static_key_true n = { .key = STATIC_KEY_INIT_TRUE }
#define DEFINE_STATIC_KEY_FALSE(n) struct static_key_false n = { .key = STATIC_KEY_INIT_FALSE }
#define DECLARE_STATIC_KEY_TRUE(n) extern struct static_key_true n
#define DECLARE_STATIC_KEY_FALSE(n) extern struct static_key_false n
static inline bool prime_ksu_key_enabled(void *key)
{
    return atomic_read(&((struct static_key *)key)->enabled) > 0;
}
static DEFINE_MUTEX(prime_ksu_key_mutex);
static inline void prime_ksu_key_enable(void *key)
{
    mutex_lock(&prime_ksu_key_mutex);
    if (!prime_ksu_key_enabled(key))
        static_key_slow_inc((struct static_key *)key);
    mutex_unlock(&prime_ksu_key_mutex);
}
static inline void prime_ksu_key_disable(void *key)
{
    mutex_lock(&prime_ksu_key_mutex);
    if (prime_ksu_key_enabled(key))
        static_key_slow_dec((struct static_key *)key);
    mutex_unlock(&prime_ksu_key_mutex);
}
#define static_key_enabled(k) prime_ksu_key_enabled(k)
#define static_key_enable(k) prime_ksu_key_enable(k)
#define static_key_disable(k) prime_ksu_key_disable(k)
#define static_branch_unlikely(k) unlikely(prime_ksu_key_enabled(k))
#define static_branch_enable(k) prime_ksu_key_enable(k)
#define static_branch_disable(k) prime_ksu_key_disable(k)
#endif
