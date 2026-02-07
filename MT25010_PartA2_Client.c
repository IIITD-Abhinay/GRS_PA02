// MT25010
// Part A2: One-Copy Implementation - Client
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
#include <sys/time.h>

#define MAX_THREADS 100

typedef struct {
    char *server_ip;
    int port;
    int message_size;
    int duration;
    int thread_id;
    unsigned long long bytes_received;
    unsigned long long messages_received;
    double total_latency_us;
} ThreadInfo;

volatile sig_atomic_t running = 1;
pthread_mutex_t stats_mutex = PTHREAD_MUTEX_INITIALIZER;
unsigned long long global_bytes_received = 0;
unsigned long long global_messages_received = 0;
double global_total_latency_us = 0;

void signal_handler(int sig) {
    running = 0;
}

double get_time_us() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (double)(tv.tv_sec * 1000000ULL + tv.tv_usec);
}

char* allocate_recv_buffer(int size) {
    void *buffer = mmap(NULL, size, PROT_READ | PROT_WRITE,
                        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (buffer == MAP_FAILED) return NULL;
    mlock(buffer, size);
    return (char*)buffer;
}

void free_recv_buffer(char *buffer, int size) {
    if (buffer) {
        munlock(buffer, size);
        munmap(buffer, size);
    }
}

void* client_thread(void *arg) {
    ThreadInfo *info = (ThreadInfo*)arg;
    
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        return NULL;
    }
    
    int opt = 1;
    setsockopt(sockfd, IPPROTO_TCP, TCP_NODELAY, &opt, sizeof(opt));
    
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(info->port);
    
    if (inet_pton(AF_INET, info->server_ip, &server_addr.sin_addr) <= 0) {
        close(sockfd);
        return NULL;
    }
    
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        close(sockfd);
        return NULL;
    }
    
    char *recv_buffer = allocate_recv_buffer(info->message_size);
    if (!recv_buffer) {
        close(sockfd);
        return NULL;
    }
    
    double start_time = get_time_us();
    double end_time = start_time + (info->duration * 1000000.0);
    
    info->bytes_received = 0;
    info->messages_received = 0;
    info->total_latency_us = 0;
    
    struct iovec iov;
    struct msghdr msgh;
    
    while (running && get_time_us() < end_time) {
        double msg_start = get_time_us();
        
        int bytes_to_receive = info->message_size;
        int total_received = 0;
        
        while (total_received < bytes_to_receive && running) {
            iov.iov_base = recv_buffer + total_received;
            iov.iov_len = bytes_to_receive - total_received;
            
            memset(&msgh, 0, sizeof(msgh));
            msgh.msg_iov = &iov;
            msgh.msg_iovlen = 1;
            
            ssize_t received = recvmsg(sockfd, &msgh, 0);
            
            if (received < 0) {
                if (errno == EINTR) continue;
                goto cleanup;
            } else if (received == 0) {
                goto cleanup;
            }
            
            total_received += received;
        }
        
        double msg_end = get_time_us();
        
        info->bytes_received += total_received;
        info->messages_received++;
        info->total_latency_us += (msg_end - msg_start);
    }
    
cleanup:
    pthread_mutex_lock(&stats_mutex);
    global_bytes_received += info->bytes_received;
    global_messages_received += info->messages_received;
    global_total_latency_us += info->total_latency_us;
    pthread_mutex_unlock(&stats_mutex);
    
    free_recv_buffer(recv_buffer, info->message_size);
    close(sockfd);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 6) {
        fprintf(stderr, "Usage: %s <server_ip> <port> <message_size> <num_threads> <duration_sec>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    char *server_ip = argv[1];
    int port = atoi(argv[2]);
    int message_size = atoi(argv[3]);
    int num_threads = atoi(argv[4]);
    int duration = atoi(argv[5]);
    
    if (num_threads > MAX_THREADS) {
        fprintf(stderr, "Max threads is %d\n", MAX_THREADS);
        return EXIT_FAILURE;
    }
    
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    signal(SIGPIPE, SIG_IGN);
    
    pthread_t threads[MAX_THREADS];
    ThreadInfo thread_info[MAX_THREADS];
    
    double test_start = get_time_us();
    
    for (int i = 0; i < num_threads; i++) {
        thread_info[i].server_ip = server_ip;
        thread_info[i].port = port;
        thread_info[i].message_size = message_size;
        thread_info[i].duration = duration;
        thread_info[i].thread_id = i;
        
        if (pthread_create(&threads[i], NULL, client_thread, &thread_info[i]) != 0) {
            perror("pthread_create failed");
            return EXIT_FAILURE;
        }
    }
    
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
    
    double test_end = get_time_us();
    double total_time_sec = (test_end - test_start) / 1000000.0;
    
    printf("\n===== RESULTS =====\n");
    printf("Total bytes received: %llu\n", global_bytes_received);
    printf("Total messages received: %llu\n", global_messages_received);
    printf("Total time: %.2f seconds\n", total_time_sec);
    
    double throughput_gbps = (global_bytes_received * 8.0) / (total_time_sec * 1e9);
    double avg_latency_us = (global_messages_received > 0) ? 
                            (global_total_latency_us / global_messages_received) : 0;
    
    printf("Throughput: %.6f Gbps\n", throughput_gbps);
    printf("Average Latency: %.6f us\n", avg_latency_us);
    
    return EXIT_SUCCESS;
}