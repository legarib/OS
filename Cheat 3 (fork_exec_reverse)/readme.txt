gcc main_program.c -o main_program
gcc reverse_display.c -o reverse_display
./main_program



Enter size of array: 5
Enter 5 elements: 7 2 9 4 1

[Parent] Sorted array: 1 2 4 7 9 
[Child] Executing reverse_display using execve()...

[Child] Array received from parent: 1 2 4 7 9 
[Child] Array in reverse order: 9 7 4 2 1 
[Child] PID: 14423 | Parent PID: 14422
[Parent] Child completed execution.



pract 3--

In child Program
Loop 1	Prints received (sorted) array.
Loop 2	Prints reverse of that array.

Step 1	Parent accepts array and sorts it.
Step 2	fork() creates child process.
Step 3	Child uses execve() to run reverse_display.
Step 4	Child receives sorted array and prints it in reverse.
Step 5	Parent waits for child and then terminates.

