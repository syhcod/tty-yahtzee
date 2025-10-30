#pragma once
#include <ncurses.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

// ===== TCP controller (simple local server, multi-client) =====
#define CTRL_PORT 5555
#define MAX_CLIENTS 8

typedef struct {
    int fd;
    struct sockaddr_in addr;
} CtrlClient;

static CtrlClient ctrl_cli[MAX_CLIENTS];

static int ctrl_srv_fd = -1;

static void ctrl_reset_clients(void) {
    for (int i = 0; i < MAX_CLIENTS; ++i) { ctrl_cli[i].fd = -1; memset(&ctrl_cli[i].addr, 0, sizeof(ctrl_cli[i].addr)); }
}

static int set_nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

static void ctrl_start_server(void) {
    ctrl_reset_clients();
    ctrl_srv_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (ctrl_srv_fd < 0) { perror("socket"); return; }
    int yes = 1;
    if (setsockopt(ctrl_srv_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes)) < 0)
        perror("setsockopt(SO_REUSEADDR)");
    struct sockaddr_in addr; memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);   // listen on all interfaces
    addr.sin_port = htons(CTRL_PORT);
    if (bind(ctrl_srv_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind"); close(ctrl_srv_fd); ctrl_srv_fd = -1; return;
    }
    if (listen(ctrl_srv_fd, MAX_CLIENTS) < 0) {
        perror("listen"); close(ctrl_srv_fd); ctrl_srv_fd = -1; return;
    }
    set_nonblocking(ctrl_srv_fd);
}

static int ctrl_get_connected_count(void) {
    int c = 0;
    for (int i = 0; i < MAX_CLIENTS; ++i) if (ctrl_cli[i].fd != -1) ++c;
    return c;
}

// Write "ip:port" into buf if client index is valid and connected; returns 1 on success, 0 otherwise.
static int ctrl_get_client_addr(int idx, char *buf, size_t buflen) {
    if (idx < 0 || idx >= MAX_CLIENTS) return 0;
    if (ctrl_cli[idx].fd == -1) return 0;
    const char *ip = inet_ntoa(ctrl_cli[idx].addr.sin_addr);
    unsigned short port = ntohs(ctrl_cli[idx].addr.sin_port);
    if (!ip) return 0;
    if (snprintf(buf, buflen, "%s:%hu", ip, port) <= 0) return 0;
    return 1;
}

static void ctrl_accept_if_needed(void) {
    if (ctrl_srv_fd == -1) return;
    for (;;) {
        struct sockaddr_in cli; socklen_t clilen = sizeof(cli);
        int fd = accept(ctrl_srv_fd, (struct sockaddr*)&cli, &clilen);
        if (fd < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) break;
            else break;
        }
        int placed = 0;
        for (int i = 0; i < MAX_CLIENTS; ++i) {
            if (ctrl_cli[i].fd == -1) {
                set_nonblocking(fd);
                ctrl_cli[i].fd = fd;
                ctrl_cli[i].addr = cli;
                placed = 1;
                break;
            }
        }
        if (!placed) {
            close(fd);
            break;
        }
    }
}

// Map controller bytes to your game's key codes.
// We ignore KEY_RESIZE and KEY_ENTER per request; '\n' will be used as Enter.
static int map_ctrl_byte(unsigned char b) {
    switch (b) {
        case 'q': case 'Q': return 'q';
        case 'h':           return 'h';             // home
        case '\n':          return '\n';            // Enter
        case 'p':           return 'p';             // roll / roll_sort
        case 'a':           return 'a';             // ASCII toggle
        case '1': case '2': case '3': case '4': case '5': return b; // choose dice
        case ']': case '[': return b;               // next/prev player (if DEBUG enabled)
        case 'k': case 'o': return b;               // debug toggles
        case 'u':           return KEY_UP;          // Up
        case 'd':           return KEY_DOWN; 
        case 'l':           return KEY_LEFT;
        case 'r':           return KEY_RIGHT;
        default:            return -1;              // unrecognized
    }
}

// Non-blocking poll for one controller byte; returns -1 if none.
// If a byte is returned, *from_player is set to the client index [0..MAX_CLIENTS-1].
static int ctrl_poll_char(int *from_player) {
    if (from_player) *from_player = -1;
    ctrl_accept_if_needed();
    for (int i = 0; i < MAX_CLIENTS; ++i) {
        int fd = ctrl_cli[i].fd;
        if (fd == -1) continue;
        unsigned char buf[32];
        ssize_t n = recv(fd, buf, sizeof(buf), 0);
        if (n > 0) {
            for (ssize_t k = 0; k < n; ++k) {
                int mapped = map_ctrl_byte(buf[k]);
                if (mapped != -1) {
                    if (from_player) *from_player = i;
                    return mapped;
                }
            }
        } else if (n == 0) {
            close(fd); ctrl_cli[i].fd = -1; memset(&ctrl_cli[i].addr, 0, sizeof(ctrl_cli[i].addr));
        } else {
            if (errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
                close(fd); ctrl_cli[i].fd = -1; memset(&ctrl_cli[i].addr, 0, sizeof(ctrl_cli[i].addr));
            }
        }
    }
    return -1;
}

static void ctrl_shutdown(void) {
    for (int i = 0; i < MAX_CLIENTS; ++i) {
        if (ctrl_cli[i].fd != -1) { close(ctrl_cli[i].fd); ctrl_cli[i].fd = -1; memset(&ctrl_cli[i].addr, 0, sizeof(ctrl_cli[i].addr)); }
    }
    if (ctrl_srv_fd != -1) { close(ctrl_srv_fd); ctrl_srv_fd = -1; }
}
// ===== end TCP controller helpers =====
