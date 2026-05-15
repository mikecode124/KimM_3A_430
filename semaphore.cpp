#include "semaphore.h"

int Semaphore::init( int *sem, int pshared, int value ) {
  *sem = value;
  return 0;
}

int Semaphore::wait( int *sem ) {
  /* Implement it by yourself */
  while (true) {
    while (atomic_flag_test_and_set_explicit(&lock, memory_order_acquire)) {
      continue; // busy / wait. Alternate implementation: " ;"
    }
    // we cannot access the below without exiting the inner loop
    if (*sem > 0) {
      (*sem)--;
      atomic_flag_clear_explicit(&lock, memory_order_release);
      return 0;
    }
    atomic_flag_clear_explicit(&lock, memory_order_release);
  }
}

int Semaphore::post( int *sem ) {
  /* Implement it by yourself */    
  while (atomic_flag_test_and_set_explicit(&lock, memory_order_acquire)) {
    ; // busy / wait. Alternate implementation: "continue;"
  }
  (*sem)++;
  atomic_flag_clear_explicit(&lock, memory_order_release);
  return 0;
}
