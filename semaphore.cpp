#include "semaphore.h"

int Semaphore::init( int *sem, int pshared, int value ) {
  // semaphore is initialized with an input count value
  *sem = value;
  return 0; // return value will always remain 0
}

int Semaphore::wait( int *sem ) {
  while (true) {
    // explicit / memory_order ensures that the code between explicit statments
    // does not change its order when the compiler creates optimized instructions
    while (atomic_flag_test_and_set_explicit(&lock, memory_order_acquire)) {
      continue; // busy / wait. Alternate implementation: " ;"
    }
    // we cannot access the below without exiting the inner loop
    // "critical section":
    if (*sem > 0) { // if semaphore count is not 0
      (*sem)--; // decrement semaphore count
      // set lock to false and end explicit ordering
      atomic_flag_clear_explicit(&lock, memory_order_release); 
      // false assignment breaks down into several commands, thus
      // atomic_flag_clear() sets lock to false in an atomic action
      // better ensuring mutual exclusion

      return 0;
    }
    // even if we cannot decrement semaphore, set lock to false
    // end explicit ordering
    atomic_flag_clear_explicit(&lock, memory_order_release);
  }
}

int Semaphore::post( int *sem ) {
  
  while (atomic_flag_test_and_set_explicit(&lock, memory_order_acquire)) {
    ; // busy / wait. Alternate implementation: "continue;"
  }
  (*sem)++; // increment semaphere count

  // set lock to false
  atomic_flag_clear_explicit(&lock, memory_order_release);
  return 0;
}
