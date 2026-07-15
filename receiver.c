#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdint.h>

// Array to track which sequence numbers we have successfully sent to the player.
// 100,000 frames is enough for ~33 minutes of audio, which is more than enough for the run.
unsigned char played[100000] = {0};

int main(void) {
    int in_fd = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in in_addr = {0};
    in_addr.sin_family = AF_INET;
    in_addr.sin_port = htons(47002);
    in_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (bind(in_fd, (struct sockaddr *)&in_addr, sizeof in_addr) < 0) {
        perror("bind 47002");
        return 1;
    }

    int out_fd = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in player = {0};
    player.sin_family = AF_INET;
    player.sin_port = htons(47020);
    player.sin_addr.s_addr = inet_addr("127.0.0.1");

    unsigned char buf[2048];
    unsigned char out_buf[164];

    for (;;) {
        ssize_t n = recvfrom(in_fd, buf, sizeof buf, 0, NULL, NULL);
        if (n <= 0) continue;

        // 1. Extract the current sequence number (first 4 bytes)
        uint32_t seq;
        memcpy(&seq, buf, 4);
        seq = ntohl(seq); // Convert from network byte order to host integer

        // Safety check to prevent array out-of-bounds
        if (seq >= 100000) continue;

        // 2. RECOVERY LOGIC: Did we get a redundant packet (324 bytes)?
        if (n == 324 && seq > 0) {
            uint32_t prev_seq = seq - 1;
            
            // Check if we missed the previous frame
            if (!played[prev_seq]) {
                // Reconstruct the lost frame: [prev_seq (4 bytes)] + [prev_payload (160 bytes)]
                uint32_t prev_seq_net = htonl(prev_seq);
                memcpy(out_buf, &prev_seq_net, 4);        // Add sequence
                memcpy(out_buf + 4, buf + 164, 160);      // Add redundant payload
                
                // Send the recovered frame to the player
                sendto(out_fd, out_buf, 164, 0, (struct sockaddr *)&player, sizeof player);
                played[prev_seq] = 1; // Mark as played
            }
        }

        // 3. Play the current frame (if we haven't already received it as a duplicate)
        if (!played[seq]) {
            // Reconstruct standard format: [seq (4 bytes)] + [current_payload (160 bytes)]
            memcpy(out_buf, buf, 164); 
            
            sendto(out_fd, out_buf, 164, 0, (struct sockaddr *)&player, sizeof player);
            played[seq] = 1; // Mark as played
        }
    }
    return 0;
}