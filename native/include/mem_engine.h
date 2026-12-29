#ifndef MEM_ENGINE_H
#define MEM_ENGINE_H

#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>

int       mem_open(pid_t pid);
void      mem_close(void);
pid_t     mem_find_process(const char *name);
int       mem_read(uintptr_t addr, void *buf, size_t len);
int       mem_write(uintptr_t addr, const void *buf, size_t len);
uintptr_t mem_find_module(const char *name);
uintptr_t mem_scan_pattern(uintptr_t start, size_t len,
                           const char *pattern, const char *mask);

#endif
