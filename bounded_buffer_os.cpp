#include "bounded_buffer_os.h"

/* Create an empty, bounded, shared FIFO buffer with n slots */
BoundedBufferOS::BoundedBufferOS( int bufsize ) {
  if ( bufsize <= 0 )
    bufsize = BUFSIZE;
  buf = new int[bufsize];
  n = bufsize;            /* Buffer holds max of n items */
  front = rear = 0;       /* Empty buffer iff front == rear */
  sem_init(&mutex, 0, 1); /* Binary semaphore for locking */
  sem_init(&full, 0, n);  /* Initially, buf has n available slots */
  sem_init(&empty, 0, 0); /* Initially, buf has zero data items */
}

/* Clean up buffer sp */
BoundedBufferOS::~BoundedBufferOS( ) {
  delete buf;
}

/* Insert item onto the rear of shared buffer sp */
void BoundedBufferOS::insert( int item ) {
  // checking full with wait() may result in sleep
  sem_wait(&full);
  // thus the mutex lock is placed after to prevent deadlock
  sem_wait(&mutex);

  // this assignment statement essentially "inserts" input value
  // at the end of buf[]
  buf[++rear % n] = item; // rear class variable is also incremented

  // unlock the mutex before post() on empty to prevent deadlock
  sem_post(&mutex);
  sem_post(&empty);
 }

/* Remove and return the first item from buffer sp */
int BoundedBufferOS::remove( )
{
  int item;
  // checking empty with wait() may result in sleep
  sem_wait(&empty);
  // thus the mutex lock is placed after to prevent deadlock
  sem_wait(&mutex);

  // this statement essentially "gets" the element at the front of buf[]
  item = buf[++front % n]; // "removal" is essentially the increment of the front variable
  // the buffer slot that was previously front can now be over-written

  // unlock the mutex before post() on full to prevent deadlock
  sem_post(&mutex);
  sem_post(&full);

  // front element is returned
  return item;
 }