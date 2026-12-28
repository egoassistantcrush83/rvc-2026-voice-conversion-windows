#ifndef PL_ENTRY_H_00D3D65F
#define PL_ENTRY_H_00D3D65F

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "rvc-2026-10e73192"
#define PL_VER "2.3.260718"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
