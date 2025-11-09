gcc bankers.c -o bankers


./bankers


Enter number of processes and resources: 3 3
Enter Allocation matrix (3x3):
1 2 3
3 2 4
5 8 5
Enter Maximum matrix (3x3):
9 7 3
3 7 4
3 6 5
Enter Available resources (3):
3 3 2




Pract 7--

four necessary condition for deadlock
  1)mutual exclusion
  2)hold and wait
  3)No Preemption
  4)Circular Wait

What is the Allocation Matrix?
The Allocation Matrix represents the current allocation of resources to each process in a system.

What is the Maximum Matrix?
It shows the maximum number of resource instances each process may need in total to complete its work.

What is the Need Matrix?
It shows the remaining resource requirement of each process.
Need[i][j]=Max[i][j]−Alloc[i][j]

what is safe sequence?
A Safe Sequence is an order of process execution such that each process can 
complete its execution successfully without causing a deadlock.

