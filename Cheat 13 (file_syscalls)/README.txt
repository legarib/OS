gcc ex13.c -o ex13
./ex13





Pract 13--
fd → file descriptor
0 → offset position.

SEEK_SET → moves pointer to beginning of the file.
O_CREAT | O_RDWR → flags to create file if it doesn’t exist and open in read–write mode
0644 → file permission (owner: read/write; others: read-only)
If open() fails, -1 is returned → prints error message and exits.