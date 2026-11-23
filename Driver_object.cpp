#include <ntddk.h>

UNICODE_STRING g_DeviceName = RTL_CONSTANT_STRING(L"\\Device\\MyCLubDoor");
UNICODE_STRING g_SymbolicLink = RTL_CONSTANT_STRING(L"\\??\\MyCLubDoor");

void ClubUnload(_In_ PDRIVER_OBJECT DriverObject) {
	IoDeleteSymbolicLink(&g_SymbolicLink);
	IoDeleteDevice(DriverObject->DeviceObject);

	KdPrint(("Club closed: Door and sign deleted\n"));
}

extern "C"
NTSTATUS DriverEntry(_In_ PDRIVER_OBJECT DriverObject, _In_ PUNICODE_STRING RegistryPath) {
	UNREFERENCED_PARAMETER(RegistryPath);

	DriverObject->DriverUnload = ClubUnload;

	PDEVICE_OBJECT DeviceObject = nullptr;

	NTSTATUS status = IoCreateDevice(
		DriverObject,
		0,
		&g_DeviceName,
		FILE_DEVICE_UNKNOWN,
		0,
		FALSE,
		&DeviceObject
	);

	if (!NT_SUCCESS(status)) {
		KdPrint(("Failed to create door: 0x%08X\n", status));
		return status;
	}

	status = IoCreateSymbolicLink(&g_SymbolicLink, &g_DeviceName);

	if (!NT_SUCCESS(status)) {
		KdPrint(("Failed to hang sign: 0x%08X\n", status));
		IoDeleteDevice(DeviceObject);
		return status;
	}

	KdPrint(("Club is open! DriverObject and DeviceObject are ready.\n"));
	return STATUS_SUCCESS;
}