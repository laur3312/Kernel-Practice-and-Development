#include <ntddk.h>

UNICODE_STRING devName = RTL_CONSTANT_STRING(L"\\Device\\MiniDev");
UNICODE_STRING symLink = RTL_CONSTANT_STRING(L"\\??\\MiniDev");

// Выгрузка: удаляем ссылку и устройство
void DriverUnload(PDRIVER_OBJECT DriverObject)
{
    IoDeleteSymbolicLink(&symLink);
    IoDeleteDevice(DriverObject->DeviceObject);
}

// Открытие и закрытие устройства
NTSTATUS OnCreateClose(PDEVICE_OBJECT DeviceObject, PIRP Irp)
{
    UNREFERENCED_PARAMETER(DeviceObject);
    Irp->IoStatus.Status = STATUS_SUCCESS;
    Irp->IoStatus.Information = 0;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);
    return STATUS_SUCCESS;
}

// Чтение (ReadFile): берём длину, выделяем память, отдаём байты
NTSTATUS OnRead(PDEVICE_OBJECT DeviceObject, PIRP Irp)
{
    UNREFERENCED_PARAMETER(DeviceObject);
    PIO_STACK_LOCATION stack = IoGetCurrentIrpStackLocation(Irp);
    ULONG len = stack->Parameters.Read.Length;

    PVOID mem = ExAllocatePool2(POOL_FLAG_NON_PAGED, len, 'iniM');
    if (mem != NULL)
    {
        RtlFillMemory(mem, len, 'A');
        RtlCopyMemory(Irp->AssociatedIrp.SystemBuffer, mem, len);
        ExFreePoolWithTag(mem, 'iniM');
    }

    Irp->IoStatus.Status = STATUS_SUCCESS;
    Irp->IoStatus.Information = len;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);
    return STATUS_SUCCESS;
}

// Старт драйвера
NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
    UNREFERENCED_PARAMETER(RegistryPath);
    PDEVICE_OBJECT devObj = NULL;

    IoCreateDevice(DriverObject, 0, &devName, FILE_DEVICE_UNKNOWN, 0, FALSE, &devObj);
    devObj->Flags |= DO_BUFFERED_IO;
    IoCreateSymbolicLink(&symLink, &devName);

    DriverObject->DriverUnload = DriverUnload;
    DriverObject->MajorFunction[IRP_MJ_CREATE] = OnCreateClose;
    DriverObject->MajorFunction[IRP_MJ_CLOSE] = OnCreateClose;
    DriverObject->MajorFunction[IRP_MJ_READ] = OnRead;
    return STATUS_SUCCESS;
}