# EmbedKit_Pratiksha_Deshmane

Name: Pratiksha Sachin Deshmane

## Module: Ring Buffer Implementation

### Description
Implemented an 8-byte circular buffer in C using the FIFO (First In, First Out) principle. The module supports writing data, reading data, checking buffer status, and tracking the number of stored bytes. It also handles buffer full and empty conditions.

### Features
- Initialize the ring buffer.
- Write a byte into the buffer.
- Read a byte from the buffer.
- Check whether the buffer is full or empty.
- Get the current number of stored bytes.
- Reuse buffer memory through circular indexing.
- Handle buffer overflow and underflow conditions.

### Build Instructions

Compiler: GCC

C Standard: C99

Compile the program using:

gcc -Wall -std=c99 ringbuf.c -o ringbuf

### Run Instructions

On Linux or Git Bash:

./ringbuf

On Windows Command Prompt:

ringbuf.exe

### Test Demonstration
1. Write 8 bytes into the buffer.
2. Attempt to write an additional byte when the buffer is full.
3. Read 3 bytes from the buffer.
4. Write 3 new bytes into the available locations.
5. Read all remaining bytes in FIFO order.
6. Attempt to read from an empty buffer.

### Expected Behaviour
- Successfully writes data when space is available.
- Rejects writes when the buffer is full.
- Reads data in FIFO order.
- Rejects reads when the buffer is empty.
- Reuses available buffer locations after reading.

### Files
- `ringbuf.c` – Contains the ring buffer implementation and demonstration using `main()`.

