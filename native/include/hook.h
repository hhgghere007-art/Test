#ifndef HOOK_H
#define HOOK_H

#include <stdint.h>

int hook_install(uintptr_t target, uintptr_t replacement);
int hook_remove(uintptr_t target);

#endif
