#include <ntddk.h>

UNICODE_STRING devName = RTL_CONSTANT_STRING(L"\\Device\\TestDev");
UNICODE_STRING symLink = RTL_CONSTANT_STRING(L"\\??\\TestDev");

void MyTest(void)
{
    KdPrint(("Место для твоего теста!\n"));
}

void SampleUnload(PDRIVER_OBJECT DriverObject)
{
    IoDeleteSymbolicLink(&symLink);
    IoDeleteDevice(DriverObject->DeviceObject);
    KdPrint(("Драйвер выгружен\n"));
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

    devObj->Flags |= DO_BUFFERED_IO;

    status = IoCreateSymbolicLink(&symLink, &devName);
    if (!NT_SUCCESS(status))
    {
        IoDeleteDevice(devObj);
        return status;
    }

    DriverObject->DriverUnload = SampleUnload;

    MyTest();

    KdPrint(("Драйвер запущен\n"));
    return STATUS_SUCCESS;
}