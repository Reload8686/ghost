#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sched.h>
#include <signal.h>
#define PORT 8880

extern void handle_web_rpc(int client_fd);

int init_system_loopback() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in address;
    int opt = 1;
    
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = htons(PORT);
    
    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 3);
    return server_fd;
}

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "cli") == 0) {
        printf("CLI Mode Active. Type 'help' for commands.\n");
        char buf[128];
        while (1) {
            printf("ghost-init> ");
            if (!fgets(buf, sizeof(buf), stdin)) break;
            if (strncmp(buf, "status", 6) == 0) printf("System Status: Running (ARM64)\n");
            else if (strncmp(buf, "stop", 4) == 0) { printf("Stopping...\n"); break; }
        }
        return 0;
    }

    int server_fd = init_system_loopback();
    printf("Daemon standby on 127.0.0.1:%d. Waiting for remote connection...\n", PORT);
    
    while (1) {
        int new_socket = accept(server_fd, NULL, NULL);
        if (new_socket < 0) continue;
        handle_web_rpc(new_socket);
        close(new_socket);
    }
    return 0;
}

