#include <efi.h>
#include <efilib.h>
#include "vm.h"

static unsigned char const guest[] = {
#include "kernel.inc"
};
static EFI_SIMPLE_TEXT_OUT_PROTOCOL *console;
static void print(CHAR16 *s)
{
    uefi_call_wrapper(console->OutputString, 2, console, s);
}
static void emit(unsigned width, unsigned event)
{
    if (event != XALL_BOOT_OK) return;
    if (width == 17) print(L"XALL: BOOT OK [17 bits]\r\n");
    if (width == 257) print(L"XALL: BOOT OK [257 bits]\r\n");
}
static xall_emit volatile event_handler = emit;
EFI_STATUS EFIAPI efi_main(EFI_HANDLE handle, EFI_SYSTEM_TABLE *table)
{
    (void)handle;
    if (!table || !table->ConOut || !table->BootServices) return EFI_UNSUPPORTED;
    console = table->ConOut;
    uefi_call_wrapper(console->ClearScreen, 1, console);
    print(L"XALL EFI prototype v0: executing the embedded guest\r\n");
    if (xall_run(guest, sizeof guest, 17, event_handler) ||
        xall_run(guest, sizeof guest, 257, event_handler)) {
        print(L"XALL: BOOT FAILED\r\n");
        print(L"Retour au menu dans 10 secondes.\r\n");
        uefi_call_wrapper(table->BootServices->Stall, 1, 10000000);
        return EFI_LOAD_ERROR;
    }
    print(L"Retour au menu dans 10 secondes.\r\n");
    uefi_call_wrapper(table->BootServices->Stall, 1, 10000000);
    print(L"XALL: retour au menu.\r\n");
    return EFI_SUCCESS;
}
