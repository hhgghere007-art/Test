#include "hook.h"
#include <sys/mman.h>
#include <stdint.h>
#include <string.h>

static uint32_t g_saved = 0;
static int      g_active = 0;

int hook_install(uintptr_t target, uintptr_t replacement) {
    if (g_active) return -1;
    uintptr_t page = target & ~0xFFFULL;
    if (mprotect((void *)page, 0x2000,
                 PROT_READ | PROT_WRITE | PROT_EXEC) != 0)
        return -1;
    uint32_t *p = (uint32_t *)target;
    g_saved = *p;
    int64_t diff = (int64_t)replacement - (int64_t)target;
    if (diff > 0x7FFFFFCLL || diff < -0x8000000LL) return -1;
    uint32_t insn = 0x14000000u | ((uint32_t)(diff >> 2) & 0x03FFFFFFu);
    *p = insn;
    __builtin___clear_cache((char *)page, (char *)(page + 0x2000));
    g_active = 1;
    return 0;
}

int hook_remove(uintptr_t target) {
    if (!g_active) return -1;
    *(uint32_t *)target = g_saved;
    __builtin___clear_cache((char *)(target & ~0xFFFULL),
                            (char *)((target & ~0xFFFULL) + 0x2000));
    g_active = 0;
    return 0;
}
