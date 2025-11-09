gcc server.c -o server
gcc client.c -o client


terminla 1

./server



terminal 2

./client




Pract 11--
shmget()	Create or access a shared memory segment
shmat()  	Attach the shared memory segment to a process’s address space
shmdt() 	Detach the shared memory segment
shmctl()	Control operations (like deleting shared memory)

Server Process:

Creates a shared memory segment using shmget().
Attaches it using shmat().
Writes a message into it.
Waits for client to read.
Detaches and removes shared memory.

Client Process:

Connects to the same shared memory (using same key).
Attaches it.
Reads the message from memory.
Displays it.
Detaches.

ftok() creates a unique key using the file name and an integer (65).
Both client and server must use the same key to access the same memory.
