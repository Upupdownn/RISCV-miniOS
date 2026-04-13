#include "os.h"


void spinlock_init(SpinLock *lock)
{
    lock->locked = 0;
}

void spinlock_lock(SpinLock *lock)
{
    while (__sync_lock_test_and_set(&lock->locked, 1)) ;
}

void spinlock_unlock(SpinLock *lock)
{
    __sync_lock_release(&lock->locked);
}