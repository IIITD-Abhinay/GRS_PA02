// MT25010
// Part A3: Zero-Copy Implementation - Server
/*
 * AI Usage Declaration (as per PA02 guidelines):
 *
 * AI Tool Used:
 * ChatGPT
 *
 * Purpose of AI usage:
 * AI was used to generate an initial reference implementation
 * for basic TCP client–server communication in C.
 *
 * Specific usage:
 * - Generating an initial skeleton for socket setup,
 *   connection handling, and send/recv logic.
 * - Providing example usage of sendmsg() and flags
 *   such as MSG_ZEROCOPY for experimentation.
 *
 * Example prompts used:
 * - "Generate a simple multithreaded TCP client and server in C."
 * - "Show an example of using sendmsg() in a Linux socket program."
 * - "How can MSG_ZEROCOPY be used with sendmsg?"
 *
 * Author’s contribution:
 * The generated code was carefully reviewed, modified,
 * extended, and debugged by the author.
 * All parameters, threading logic, message structures,
 * and experimental behavior were customized by the author,
 * and the author understands the functionality of each part
 * of the code used in the assignment.
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <sys/mman.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <signal.h>
#include <errno.h>

#define MAX_CLIENTS 100
#define BACKLOG 50
#define SO_ZEROCOPY 60

typedef struct {
    char *field1;
    char *field2;
    char *field3;
    char *field4;
    char *field5;
    char *field6;
    char *field7;
    char *field8;
} Message;

typedef struct {
    int client_fd;
    int message_size;
    int thread_id;
} ClientInfo;

volatile sig_atomic_t running = 1;
pthread_mutex_t stats_mutex = PTHREAD_MUTEX_INITIALIZER;
unsigned long long total_bytes_sent = 0;
unsigned long long total_messages_sent = 0;

void signal_handler(int sig) {
    running = 0;
}

Message* create_message(int message_size) {
    Message *msg = (Message*)malloc(sizeof(Message));
    if (!msg) return NULL;
    
    int field_size = message_size / 8;
    
    msg->field1 = (char*)malloc(field_size);
    msg->field2 = (char*)malloc(field_size);
    msg->field3 = (char*)malloc(field_size);
    msg->field4 = (char*)malloc(field_size);
    msg->field5 = (char*)malloc(field_size);
    msg->field6 = (char*)malloc(field_size);
    msg->field7 = (char*)malloc(field_size);
    msg->field8 = (char*)malloc(field_size);
    
    if (!msg->field1 || !msg->field2 || !msg->field3 || !msg->field4 ||
        !msg->field5 || !msg->field6 || !msg->field7 || !msg->field8) {
        free(msg);
        return NULL;
    }
    
    memset(msg->field1, 'A', field_size);
    memset(msg->field2, 'B', field_size);
    memset(msg->field3, 'C', field_size);
    memset(msg->field4, 'D', field_size);
    memset(msg->field5, 'E', field_size);
    memset(msg->field6, 'F', field_size);
    memset(msg->field7, 'G', field_size);
    memset(msg->field8, 'H', field_size);
    
    return msg;
}

void free_message(Message *msg) {
    if (msg) {
        free(msg->field1);
        free(msg->field2);
        free(msg->field3);
        free(msg->field4);
        free(msg->field5);
        free(msg->field6);
        free(msg->field7);
        free(msg->field8);
        free(msg);
    }
}

char* allocate_zerocopy_buffer(int size) {
    void *buffer = mmap(NULL, size, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (buffer == MAP_FAILED) return NULL;
    mlock(buffer, size);
    return (char*)buffer;
}

void free_zerocopy_buffer(char *buffer, int size) {
    if (buffer) {
        munlock(buffer, size);
        munmap(buffer, size);
    }
}

void* client_handler(void *arg) {
    ClientInfo *info = (ClientInfo*)arg;
    int client_fd = info->client_fd;
    int message_size = info->message_size;
    
    int opt = 1;
    setsockopt(client_fd, SOL_SOCKET, SO_ZEROCOPY, &opt, sizeof(opt));
    
    Message *msg = create_message(message_size);
    if (!msg) {
        close(client_fd);
        free(info);
        return NULL;
    }
    
    char *send_buffer = allocate_zerocopy_buffer(message_size);
    if (!send_buffer) {
        free_message(msg);
        close(client_fd);
        free(info);
        return NULL;
    }
    
    int field_size = message_size / 8;
    int offset = 0;
    memcpy(send_buffer + offset, msg->field1, field_size); offset += field_size;
    memcpy(send_buffer + offset, msg->field2, field_size); offset += field_size;
    memcpy(send_buffer + offset, msg->field3, field_size); offset += field_size;
    memcpy(send_buffer + offset, msg->field4, field_size); offset += field_size;
    memcpy(send_buffer + offset, msg->field5, field_size); offset += field_size;
    memcpy(send_buffer + offset, msg->field6, field_size); offset += field_size;
    memcpy(send_buffer + offset, msg->field7, field_size); offset += field_size;
    memcpy(send_buffer + offset, msg->field8, field_size); offset += field_size;
    
    unsigned long long bytes_sent = 0;
    unsigned long long messages_sent = 0;
    
    struct iovec iov;
    iov.iov_base = send_buffer;
    iov.iov_len = message_size;
    
    struct msghdr msgh;
    memset(&msgh, 0, sizeof(msgh));
    msgh.msg_iov = &iov;
    msgh.msg_iovlen = 1;
    
    while (running) {
        // ZERO-COPY: NIC DMA directly from user buffer, no copying
        ssize_t sent = sendmsg(client_fd, &msgh, MSG_ZEROCOPY);
        
        if (sent <= 0) {
            if (errno == EINTR) continue;
            if (errno == ENOBUFS) {
                usleep(1000);
                continue;
            }
            break;
        }
        
        bytes_sent += sent;
        messages_sent++;
        usleep(100);
    }
    
    pthread_mutex_lock(&stats_mutex);
    total_bytes_sent += bytes_sent;
    total_messages_sent += messages_sent;
    pthread_mutex_unlock(&stats_mutex);
    
    free_zerocopy_buffer(send_buffer, message_size);
    free_message(msg);
    close(client_fd);
    free(info);
    
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <port> <message_size>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    int port = atoi(argv[1]);
    int message_size = atoi(argv[2]);
    
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    signal(SIGPIPE, SIG_IGN);
    
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket failed");
        return EXIT_FAILURE;
    }
    
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    setsockopt(server_fd, IPPROTO_TCP, TCP_NODELAY, &opt, sizeof(opt));
    
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);
    
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(server_fd);
        return EXIT_FAILURE;
    }
    
    if (listen(server_fd, BACKLOG) < 0) {
        perror("listen failed");
        close(server_fd);
        return EXIT_FAILURE;
    }
    
    pthread_t threads[MAX_CLIENTS];
    int thread_count = 0;
    
    while (running && thread_count < MAX_CLIENTS) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        
        int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            if (errno == EINTR) continue;
            continue;
        }
        
        ClientInfo *info = (ClientInfo*)malloc(sizeof(ClientInfo));
        info->client_fd = client_fd;
        info->message_size = message_size;
        info->thread_id = thread_count;
        
        if (pthread_create(&threads[thread_count], NULL, client_handler, info) != 0) {
            close(client_fd);
            free(info);
            continue;
        }
        
        pthread_detach(threads[thread_count]);
        thread_count++;
    }
    
    close(server_fd);
    return EXIT_SUCCESS;
}