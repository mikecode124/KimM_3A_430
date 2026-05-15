#include "bounded_buffer_hw.h"
#include <iostream>

/* Create an empty, bounded, shared FIFO buffer with n slots */
BoundedBufferHW::BoundedBufferHW( int bufsize ) {
  if ( bufsize <= 0 )
    bufsize = BUFSIZE;
  buf = new int[bufsize];
  n = bufsize;              /* Buffer holds max of n items */
  front = rear = 0;         /* Empty buffer iff front == rear */
  sem_m.init(&mutex, 0, 1); /* Binary semaphore for locking */
  sem_f.init(&full, 0, n);  /* Initially, buf has n available slots */
  sem_e.init(&empty, 0, 0); /* Initially, buf has zero data items */
}

/* Clean up buffer sp */
BoundedBufferHW::~BoundedBufferHW( ) {
  delete buf;
}

/* Insert item onto the rear of shared buffer sp */
void BoundedBufferHW::insert( int item ) {
  // checking full with wait() may result in sleep
  sem_f.wait(&full);
  // thus the mutex lock is placed after to prevent deadlock
  sem_e.wait(&mutex);

  // this assignment statement essentially "inserts" input value
  // at the end of buf[]
  buf[++rear % n] = item; // rear is also incremented

  // unlock the mutex before post() on empty to prevent deadlock
  sem_m.post(&mutex);
  sem_e.post(&empty);
 }

/* Remove and return the first item from buffer sp */
int BoundedBufferHW::remove( )
{
  int item;
  // checking empty with wait() may result in sleep
  sem_e.wait(&empty);
  // thus the mutex lock is placed after to prevent deadlock
  sem_m.wait(&mutex);

  // this statement essentially "gets" the element at the front of buf[]
  item = buf[++front % n]; // "removal" is essentially the increment of the front variable
  // the buffer slot that was previously front can now be over-written

  // unlock the mutex before post() on full to prevent deadlock
  sem_m.post(&mutex);
  sem_f.post(&full);
  
  // front element is returned
  return item;
 }

