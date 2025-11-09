// ============================================================
// FILE: fifo_client.c
// DESCRIPTION:
//   Client process for FULL-DUPLEX FIFO (Named Pipe) communication.
//
//   ➤ Writes a message to FIFO1 (client → server)
//   ➤ Reads processed result from FIFO2 (server → client)
// ============================================================

#include <stdio.h>
#include <unistd.h>    // For read(), write(), close(), unlink()
#include <sys/stat.h>  // For mkfifo()
#include <fcntl.h>     // For open()

#define MAX_BUFF 1024  // Buffer size for reading/writing data

int main() {
    // --- Variable Declarations ---
    int fd1, fd2;                  // File descriptors for FIFO communication
                                   // fd1 → for writing to server (FIFO1)
                                   // fd2 → for reading from server (FIFO2)

    int c = 0;                     // Counter used while reading user input
    char buff[MAX_BUFF];           // Buffer for storing user input message
    char buff2[MAX_BUFF];          // Buffer for storing server's processed result
    char ch;                       // Temporary variable for reading a character
    char *myfifo1 = "myfifo1";     // FIFO1 filename for client → server communication
    char *myfifo2 = "myfifo2";     // FIFO2 filename for server → client communication

    // --- Step 1: Create FIFO1 (if it doesn't already exist) ---
    int res = mkfifo(myfifo1, 0777); // 0777 = full read/write/execute permissions
    if (res == -1) {
        printf("Note: FIFO1 already exists or could not be created.\n");
    } else {
        printf("FIFO1 created successfully.\n");
    }

    // --- Step 2: Take Input from User ---
    printf("\nEnter a message to send to the server (end with #):\n");
    fd1 = open(myfifo1, O_WRONLY);  // Open FIFO1 in write-only mode

    while ((ch = getchar()) != '#') // Read characters until user enters '#'
        buff[c++] = ch;
    buff[c] = '\0';                 // Terminate string properly

    // --- Step 3: Write User Message into FIFO1 ---
    write(fd1, buff, sizeof(buff)); // Send the entire buffer to server
    close(fd1);                     // Close FIFO1 (important to signal EOF to server)
    printf("\n Message written to FIFO1 and sent to server.\n");

    // --- Step 4: Open FIFO2 to Read Server’s Processed Result ---
    fd2 = open(myfifo2, O_RDONLY);  // Open FIFO2 in read-only mode
    read(fd2, &buff2, MAX_BUFF);    // Read processed data from server
    printf("\n Processed result received from server:\n%s\n", buff2);
    close(fd2);

    // --- Step 5: Cleanup ---
    unlink(myfifo2); // Remove FIFO2 file from filesystem (optional for cleanup)
    printf("\n Client process finished.\n");

    return 0;
}



// ============================================================
// FILE: fifo_server.c
// DESCRIPTION:
//   Server process for FULL-DUPLEX FIFO (Named Pipe) communication.
//
//   ➤ Reads message from FIFO1 (client → server)
//   ➤ Counts number of LINES, WORDS, and CHARACTERS
//   ➤ Sends result back to client through FIFO2 (server → client)
// ============================================================

#include <stdio.h>
#include <unistd.h>    // For read(), write(), close(), unlink()
#include <sys/stat.h>  // For mkfifo()
#include <fcntl.h>     // For open()

#define MAX_BUF 1024   // Buffer size

int main() {
    // --- Variable Declarations ---
    int words = 0, lines = 0, chars = 0; // Counters for text statistics
    FILE *fp;                            // File pointer to save results
    char buf[MAX_BUF];                   // Buffer to store received message from client
    int fd, fd1;                         // File descriptors:
                                         // fd → used to read from FIFO1 (client → server)
                                         // fd1 → used to write to FIFO2 (server → client)
    int i = 0;                           // Iterator for parsing the buffer

    // FIFO filenames (same names as used by client)
    char *myfifo1 = "myfifo1";           // FIFO for reading message from client
    char *myfifo2 = "myfifo2";           // FIFO for sending processed result back

    // --- Step 1: Create FIFO2 for Sending Data Back to Client ---
    mkfifo(myfifo2, 0777); // Create FIFO2 (if not exists)

    // --- Step 2: Read Message from FIFO1 ---
    fd = open(myfifo1, O_RDONLY);       // Open FIFO1 for reading client data
    read(fd, buf, MAX_BUF);             // Read message into 'buf'
    close(fd);                          // Close FIFO1
    printf("\n Message received from client:\n%s\n", buf);

    // --- Step 3: Count Lines, Words, and Characters ---
    while (buf[i] != '\0') {
        if (buf[i] == ' ' || buf[i] == '\n') {
            words++;                    // Increment word count on space/newline
        } else {
            chars++;                    // Count non-space characters
        }
        if (buf[i] == '\n') {
            lines++;                    // Count line breaks
        }
        i++;
    }
    words++;                            // Count last word
    lines++;                            // Count last line (if no '\n' at end)

    // --- Step 4: Display Results on Server Terminal ---
    printf(" Text Statistics:\n");
    printf(" Lines : %d\n", lines);
    printf("  Words : %d\n", words);
    printf("  Chars : %d\n", chars);

    // --- Step 5: Save Results into a File ---
    fp = fopen("result.txt", "w");
    fprintf(fp, "No. of lines: %d\n", lines);
    fprintf(fp, "No. of words: %d\n", words);
    fprintf(fp, "No. of chars: %d\n", chars);
    fclose(fp);
    printf("\n Results saved to 'result.txt'.\n");

    // --- Step 6: Send Results Back to Client via FIFO2 ---
    fd1 = open(myfifo2, O_WRONLY);      // Open FIFO2 in write-only mode
    system("cat result.txt > myfifo2"); // Redirect file contents into FIFO2
    close(fd1);
    printf("\n Result sent back to client through FIFO2.\n");

    // --- Step 7: Cleanup ---
    unlink(myfifo1); // Remove FIFO1 (optional cleanup)
    printf("\n Server process finished.\n");

    return 0;
}







// gcc fifo_server.c -o server
// ./server


// gcc fifo_client.c -o client
// ./client
// Enter a message:
// Hello world how are you#
// Contents written to FIFO1.

// Received processed result from server:
// No. of lines: 1
// No. of words: 5
// No. of chars: 19




