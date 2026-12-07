#ifndef XALL_VM_H
#define XALL_VM_H
#define XALL_MAX_BITS 257
enum xall_event { XALL_BOOT_OK = 1 };
typedef void (*xall_emit)(unsigned width, unsigned event);
int xall_run(const unsigned char *image, unsigned len, unsigned bits, xall_emit emit);
#endif
