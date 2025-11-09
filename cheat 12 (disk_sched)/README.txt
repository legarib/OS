gcc -o disk_scheduling disk_scheduling.c

./disk_scheduling



Enter number of requests: 5
Enter 5 request track numbers:
95 180 34 119 11
Enter initial head position: 50
Enter disk size: 200

Assuming head moves away from spindle (toward higher tracks)

SSTF order: 50 -> 34 -> 11 -> 95 -> 119 -> 180
Total head movement (SSTF): 389

SCAN (outward first) order: 50 -> 95 -> 119 -> 180 -> 34 -> 11
Total head movement (SCAN): 409

C-LOOK (outward first) order: 50 -> 95 -> 119 -> 180 -> 11 -> 34
Total head movement (C-LOOK): 382




Pract 12--

1. SSTF (Shortest Seek Time First)
Example:
Requests: 82, 170, 43, 140, 24, 16, 190
Head = 50
Serve in order of minimum distance: 43 → 24 → 16 → 82 → 140 → 170 → 190.

2. SCAN
Head moves in one direction (toward higher tracks)
then reverses direction after reaching the end.

Sorted order: 16, 24, 43, 82, 140, 170, 190
🧩 Step 2: Head = 50 → moving upward (toward higher tracks)
Requests greater than 50: 82, 140, 170, 190
Requests less than 50: 43, 24, 16

🧩 Step 3: SCAN Movement
Start from 50, move toward higher cylinders first:

50 → 82 → 140 → 170 → 190
Then reverse direction, move back toward lower cylinders:

190 → 43 → 24 → 16
🧮 Step 4: Calculate Head Movements
Move	From	To	Movement
1	50	82	32
2	82	140	58
3	140	170	30
4	170	190	20
5	190	43	147
6	43	24	19
7	24	16	8

✅ Total Head Movement = 32 + 58 + 30 + 20 + 147 + 19 + 8 = 314 tracks

3.Circular look
Sorted order: 16, 24, 43, 82, 140, 170, 190
🧩 Step 2: Head = 50 → moving toward higher tracks
Requests greater than 50: 82, 140, 170, 190
Requests less than 50: 43, 24, 16

🧩 Step 3: C-LOOK Movement
Unlike SCAN, C-LOOK does not go to the end of the disk — it jumps directly to the lowest request after finishing the higher end.

Move upward first → 50 → 82 → 140 → 170 → 190

Then jump back to the lowest request (16)
and continue upward → 16 → 24 → 43

🧮 Step 4: Calculate Head Movements
Move	From	To	Movement
1	50	82	32
2	82	140	58
3	140	170	30
4	170	190	20
Jump	190	16	(not physical movement)
5	16	24	8
6	24	43	19

✅ Total Head Movement = 32 + 58 + 30 + 20 + 8 + 19 = 167 tracks
