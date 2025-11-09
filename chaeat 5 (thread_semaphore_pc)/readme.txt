gcc producer_consumer.c -o producer_consumer -lpthread
./producer_consumer




Pract 5--

What is a Semaphore?
A semaphore is a synchronization tool used in operating systems and  to control access to shared resources
A semaphore is simply a variable  that keeps track of available resources

It works with two atomic operations: 
sem_wait() → (try to acquire a resource).
sem_post() → (release the resource).

Counting Semaphore
Used when multiple resources are available.

What is Mutex?
A mutex allows only one thread to access at a time.

Producer-consumer Problem
 multiple producers generate data items and place them into  shared buffer
 multiple consumers remove items.
 The challenge: coordinate producers and consumers so they don't:

 Overwrite (producer writes when buffer full)
 Read invalid data (consumer reads when buffer empty)
 Produce race conditions when accessing shared variables

Solution idea used here:
A counting semaphore empty, Producers sem_wait(empty) before producing and sem_post(full) after.
A counting semaphore full, Consumers sem_wait(full) before consuming and sem_post(empty) after.
