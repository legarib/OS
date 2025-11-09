gcc main_program.c -o main_program
gcc child_sort.c -o child_sort
./main_program



pract 2--

1)What is the use of fork()?
It creates a new process (child) from the current process (parent).

2)What does execve() do?
new program run inside the current process

3)Why do we use wait() in the parent process?
 parent wait until the child process finishes execution.

4)What are getpid() and getppid() used for?
getpid() gives current process ID; getppid() gives parent process ID.

5)pid > 0 → Running in parent process

pid == 0 → Running in child process

pid < 0 → Error

Orphan Process
Child keeps running after parent exits

Zombie Process
Child finishes, but parent hasn’t yet called wait()