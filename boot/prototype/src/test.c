#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "vm.h"
static const unsigned char kernel[] = {
#include "kernel.inc"
};
static unsigned events, observed;
static void emit(unsigned width, unsigned event)
{
    assert(event == XALL_BOOT_OK);
    events++;
    observed = width;
    if (width == 17 || width == 257) printf("XALL: BOOT OK [%u bits]\n", width);
}
int main(void)
{
    for (unsigned n = 9; n <= 257; n++) {
        events = 0;
        assert(xall_run(kernel, sizeof kernel, n, emit) == 0);
        assert(events == 1 && observed == n);
    }
    unsigned char bad[sizeof kernel];
    memcpy(bad, kernel, sizeof kernel);
    bad[0] = 0;
    assert(xall_run(bad, sizeof bad, 17, emit) < 0);
    assert(xall_run(kernel, sizeof kernel - 1, 17, emit) < 0);
    memcpy(bad, kernel, sizeof kernel);
    bad[6] = 255;
    assert(xall_run(bad, sizeof bad, 17, emit) < 0);
    memcpy(bad, kernel, sizeof kernel);
    bad[6 + 5 * 3 + 1] = 255;
    assert(xall_run(bad, sizeof bad, 257, emit) < 0);
    assert(xall_run(kernel, sizeof kernel, 8, emit) < 0);
    assert(xall_run(kernel, sizeof kernel, 258, emit) < 0);
    puts("249 widths passed; invalid images, opcodes, and branch targets rejected.");
}
