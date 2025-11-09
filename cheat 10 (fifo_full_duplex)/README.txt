run server


terminal 1----->>>


gcc fifoserver.c -o fifoserver

./fifoserver


Then run the client in another terminal:


terminal 2------->>>

gcc fifoclient.c -o fifoclient

./fifoclient




Pract 10--
mkfifo() is used to create a named pipe (FIFO) in the file system.
It stands for "make FIFO".

Data flows in both directions (Client → Server and Server → Client).

Working:
Client takes a sentence → sends to Server via myfifo1.
Server reads it, counts characters, words, and lines, writes the result into a file, and sends result back through myfifo2.
Client receives the result and displays it on screen.
