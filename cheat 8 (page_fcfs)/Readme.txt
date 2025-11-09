gcc fcfs.c -o fcfs


./fcfs




*** PAGE REPLACEMENT ALGORITHM: FCFS ***
1. Enter Data
2. FCFS
3. Exit
Enter your choice: 1
Enter length of page reference sequence: 5
Enter the page reference sequence: 1 2 3 4 1
Enter number of frames: 3

*** PAGE REPLACEMENT ALGORITHM: FCFS ***
1. Enter Data
2. FCFS
3. Exit
Enter your choice: 2

For 1: 1
For 2: 1 2
For 3: 1 2 3
For 4: 4 2 3
For 1: 4 1 3
Total number of page faults: 5






Pract 8--
FCFS Page Replacement Algorithm
Working principle:
The page that entered memory first is the first to be replaced when a new page needs to be loaded.


Reference String: 1, 2, 3, 1, 4, 5
Number of frames: 3

Step	PagesinMemory	Page Fault
1	1	✅
2	1, 2	✅
3	1, 2, 3	✅
4	2, 3, 1	
5	3, 1, 4	✅
6	1, 4, 5	✅

Total Page Faults = 5

what is page fault?
A Page Fault occurs when a process tries to access a page that is not currently present in main memory (RAM).

