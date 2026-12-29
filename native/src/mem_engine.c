#include "mem_engine.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <ctype.h>

static int g_fd = -1;
static pid_t g_pid = -1;

static int read_file(const char *path, char *buf, size_t len) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) return -1;
    ssize_t n = read(fd, buf, len - 1);
    close(fd);
    if (n < 0) return -1;
    buf[n] = 0;
    return (int)n;
}

pid_t mem_find_process(const char *name) {
    DIR *d = opendir("/proc");
    if (!d) return -1;
    struct dirent *e;
    char path[256], buf[512];
    pid_t found = -1;
    while ((e = readdir(d))) {
        if (!isdigit((unsigned char)e->d_name[0])) continue;
        snprintf(path, sizeof(path), "/proc/%s/cmdline", e->d_name);
        if (read_file(path, buf, sizeof(buf)) > 0 && strstr(buf, name)) {
            found = (pid_t)atoi(e->d_name);
            break;
        }
    }
    closedir(d);
    return found;
}

int mem_open(pid_t pid) {
    if (g_fd >= 0) close(g_fd);
    char path[64];
    snprintf(path, sizeof(path), "/proc/%d/mem", pid);
    g_fd = open(path, O_RDWR);
    if (g_fd < 0) g_fd = open(path, O_RDONLY);
    if (g_fd < 0) return -1;
    g_pid = pid;
    return 0;
}

void mem_close(void) {
    if (g_fd >= 0) { close(g_fd); g_fd = -1; }
    g_pid = -1;
}

int mem_read(uintptr_t addr, void *buf, size_t len) {
    if (g_fd < 0) return -1;
    ssize_t n = pread(g_fd, buf, len, (off_t)addr);
    return (n == (ssize_t)len) ? 0 : -1;
}

int mem_write(uintptr_t addr, const void *buf, size_t len) {
    if (g_fd < 0) return -1;
    ssize_t n = pwrite(g_fd, buf, len, (off_t)addr);
    return (n == (ssize_t)len) ? 0 : -1;
}

uintptr_t mem_find_module(const char *name) {
    char path[64], line[512];
    snprintf(path, sizeof(path), "/proc/%d/maps", g_pid);
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    uintptr_t base = 0;
    while (fgets(line, sizeof(line), f)) {
        if (strstr(line, name)) {
            base = (uintptr_t)strtoull(line, NULL, 16);
            break;
        }
    }
    fclose(f);
    return base;
}

uintptr_t mem_scan_pattern(uintptr_t start, size_t len,
                           const char *pattern, const char *mask) {
    size_t plen = strlen(mask);
    if (!plen || len < plen) return 0;
    unsigned char *buf = (unsigned char *)malloc(len);
    if (!buf) return 0;
    if (mem_read(start, buf, len) != 0) { free(buf); return 0; }
    uintptr_t result = 0;
    for (size_t i = 0; i + plen <= len; i++) {
        int ok = 1;
        for (size_t j = 0; j < plen; j++) {
            if (mask[j] == 'x' &&
                buf[i + j] != (unsigned char)pattern[j]) { ok = 0; break; }
        }
        if (ok) { result = start + i; break; }
    }
    free(buf);
    return result;
}
