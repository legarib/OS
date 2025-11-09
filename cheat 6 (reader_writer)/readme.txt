gcc ReaderWriter_RPriority.c -o ReaderWriter_RPriority -lpthread
./ReaderWriter_RPriority





Pract 6--

Objective
To allow multiple readers to read at the same time but ensure that:
No reader reads when a writer is writing.
No writer writes when a reader is reading.
No two writers write simultaneously.

x → protects access to readcount
   wsem → ensures mutual exclusion between readers and writers

Synchronization means coordinating the execution of multiple threads
   or processes so that they can work together without conflict when sharing resources.
