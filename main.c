#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>


// Integer types
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;
// Unsigned integer types
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
// Floating point types
typedef float f32;
typedef double f64;
// Boolean type
// This works because in C, 
// any non-zero value is considered true,
// and zero is considered false.
typedef i8 b8;
typedef i32 b32;

#define PORT 8080
#define BACKLOG 10


int main() {
        // Step 1: Create server socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    if (server_fd <0) {
        perror("socket failed");
        return EXIT_FAILURE;
    }

    printf("Server socket created: %d\n", server_fd);

    // Step 2: Configure server address
    struct sockaddr_in server_addr;

    // Zero out the server address structure = meaning all fields are set to 0
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET; 
    server_addr.sin_port = htons(PORT); // Port number (use htons to convert to network byte order)

    // Step 3: Bind the socket to the Port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("bind failed");
            close(server_fd);            
            return EXIT_FAILURE;            
        }

    printf("Socket bound to port %d\n", PORT);
    
    // Step 4: Start Listening
    if (listen(server_fd, BACKLOG) < 0) {
        perror("listen failed");
        close(server_fd);
        return EXIT_FAILURE;
    }

    printf("Sever listening on port %d\n", PORT);   

    // Step 5: Keep Server Running
    while (1) {
        // Server waits for now
    }
    
    close(server_fd);

    return 0;
}

