#include <ntddk.h>

UNICODE_STRING devName = RTL_CONSTANT_STRING(L"\\Device\\MyDev");

void DriverUnload(PDRIVER_OBJECT DriverObject)
{
    IoDeleteDevice(DriverObject->DeviceObject);
    KdPrint(("Устройство удалено, выгружаемся!\n"));
}

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
    UNREFERENCED_PARAMETER(RegistryPath);

    PDEVICE_OBJECT devObj = NULL;

    NTSTATUS status = IoCreateDevice(
        DriverObject,
        0,
        &devName,
        FILE_DEVICE_UNKNOWN,
        0,
        FALSE,
        &devObj
    );

    if (!NT_SUCCESS(status))
    {
        return status;
    }

    DriverObject->DriverUnload = DriverUnload;

    KdPrint(("Драйвер и устройство созданы!\n"));
    return STATUS_SUCCESS;
}