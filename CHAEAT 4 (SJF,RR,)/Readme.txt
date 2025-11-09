gcc cpu_scheduling.c -o cpu_scheduling

./cpu_scheduling




Pract 4--

1. Shortest Job First (Preemptive)
*****check arrival time of each process if there is a same arrival time for two
   process then check burst time. the process which has less burst time this execute first.

   *Update remaining burst times after every execution.

   *When a process finishes, calculate WT and TAT.

2. Round Robin
*****Each process gets a fixed time quantum (q).

   *If a process doesn’t finish within that time, it’s placed at the end of the ready queue.

   *Suitable for time-sharing systems.

Waiting Time (WT) = Turnaround Time - Burst Time
Turnaround Time (TAT) = Completion Time - Arrival Time

What is SJF Scheduling?
Shortest Job First executes the process with the smallest burst time first.

What is Round Robin Scheduling?
Each process gets equal time slices (time quantum) in a cyclic order

*shortest= index of the process
*check= flag to see if any process is read
