#include "driver.h"
#include "hook.h"
#include "cleaner.h"

// burda asıl işler dönüyo abi
static NTSTATUS RealEntry(PDRIVER_OBJECT DriverObject)
{
    // önce hook kuralım ki haberleşebilelim
    if (!Hook::Install(&Hook::Handler)) {
        return STATUS_UNSUCCESSFUL; // olmadı abi
    }

    // şimdi izleri temizleyek kimse görmesin bizi
    CleanAllTraces(DriverObject);

    return STATUS_SUCCESS;
}

extern "C" NTSTATUS DriverEntry(
    PDRIVER_OBJECT  DriverObject,
    PUNICODE_STRING RegistryPath)
{
    UNREFERENCED_PARAMETER(RegistryPath);
    return RealEntry(DriverObject);
}
