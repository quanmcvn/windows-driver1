#include <ntddk.h>
#include <ntstrsafe.h>

#define DEVICE_NAME L"\\Device\\MyDriver1"
#define SYMLINK_NAME L"\\DosDevices\\MyDriver1"

VOID MyDbgPrint(_In_z_ _Printf_format_string_ PCSTR Format, ...) {
	CHAR buffer[512];
	va_list args;

	va_start(args, Format);

	RtlStringCbPrintfA(buffer, sizeof(buffer), "MyDriver1: ");

	RtlStringCbVPrintfA(buffer + strlen(buffer), sizeof(buffer) - strlen(buffer), Format, args);

	va_end(args);

	DbgPrint("%s", buffer);
}

VOID DriverUnload(PDRIVER_OBJECT DriverObject);
NTSTATUS DispatchCreateClose(PDEVICE_OBJECT deviceObject, PIRP Irp);
NTSTATUS DispatchDeviceControl(PDEVICE_OBJECT deviceObject, PIRP Irp);

#define IOCTL_HELLO CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)

VOID DriverUnload(PDRIVER_OBJECT DriverObject) {
	UNICODE_STRING symLink;

	RtlInitUnicodeString(&symLink, SYMLINK_NAME);

	IoDeleteSymbolicLink(&symLink);

	IoDeleteDevice(DriverObject->DeviceObject);

	MyDbgPrint("WDM Driver Unloaded\n");
}

NTSTATUS DispatchCreateClose(PDEVICE_OBJECT deviceObject, PIRP Irp) {
	UNREFERENCED_PARAMETER(deviceObject);

	Irp->IoStatus.Status = STATUS_SUCCESS;
	Irp->IoStatus.Information = 0;

	IoCompleteRequest(Irp, IO_NO_INCREMENT);

	return STATUS_SUCCESS;
}

NTSTATUS DispatchWrite(PDEVICE_OBJECT DeviceObject, PIRP Irp) {
	UNREFERENCED_PARAMETER(DeviceObject);

	PIO_STACK_LOCATION stack;
	PVOID buffer;
	ULONG length;

	stack = IoGetCurrentIrpStackLocation(Irp);

	length = stack->Parameters.Write.Length;
	buffer = Irp->AssociatedIrp.SystemBuffer;

	if (buffer && length) {
		MyDbgPrint("User says: %s\n", buffer);
	}

	Irp->IoStatus.Status = STATUS_SUCCESS;
	Irp->IoStatus.Information = length;

	IoCompleteRequest(Irp, IO_NO_INCREMENT);

	return STATUS_SUCCESS;
}

NTSTATUS DispatchRead(PDEVICE_OBJECT DeviceObject, PIRP Irp) {
	UNREFERENCED_PARAMETER(DeviceObject);

	PIO_STACK_LOCATION stack;
	ULONG bytesToCopy;
	const char data[] = "Hello from kernel (readfile)!";

	stack = IoGetCurrentIrpStackLocation(Irp);

	bytesToCopy = min(stack->Parameters.Read.Length, sizeof(data) - 1);

	RtlCopyMemory(Irp->AssociatedIrp.SystemBuffer, data, bytesToCopy);

	Irp->IoStatus.Status = STATUS_SUCCESS;
	Irp->IoStatus.Information = bytesToCopy;

	IoCompleteRequest(Irp, IO_NO_INCREMENT);

	return STATUS_SUCCESS;
}


NTSTATUS DispatchDeviceControl(PDEVICE_OBJECT deviceObject, PIRP Irp) {
	UNREFERENCED_PARAMETER(deviceObject);
	PIO_STACK_LOCATION stack;

	stack = IoGetCurrentIrpStackLocation(Irp);

	ULONG ioctl = stack->Parameters.DeviceIoControl.IoControlCode;

	NTSTATUS status = STATUS_SUCCESS;

	switch (ioctl) {
	case IOCTL_HELLO: {
		char* buffer = (char*)Irp->AssociatedIrp.SystemBuffer;

		MyDbgPrint(("User says: %s\n", buffer));

		strcpy(buffer, "Hello from kernel");

		Irp->IoStatus.Information = strlen(buffer) + 1;

		break;
	}

	default:
		status = STATUS_INVALID_DEVICE_REQUEST;
		break;
	}

	Irp->IoStatus.Status = status;

	IoCompleteRequest(Irp, IO_NO_INCREMENT);

	return status;
}


NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
	UNREFERENCED_PARAMETER(RegistryPath);
	UNICODE_STRING devName;
	UNICODE_STRING symLink;
	PDEVICE_OBJECT deviceObject;

	RtlInitUnicodeString(&devName, DEVICE_NAME);

	NTSTATUS status = IoCreateDevice(DriverObject, 0, &devName, FILE_DEVICE_UNKNOWN,
	                                 FILE_DEVICE_SECURE_OPEN, FALSE, &deviceObject);

	if (!NT_SUCCESS(status))
		return status;

	RtlInitUnicodeString(&symLink, SYMLINK_NAME);

	IoCreateSymbolicLink(&symLink, &devName);

	deviceObject->Flags |= DO_BUFFERED_IO;

	DriverObject->MajorFunction[IRP_MJ_CREATE] = DispatchCreateClose;

	DriverObject->MajorFunction[IRP_MJ_CLOSE] = DispatchCreateClose;

	DriverObject->MajorFunction[IRP_MJ_WRITE] = DispatchWrite;

	DriverObject->MajorFunction[IRP_MJ_READ] = DispatchRead;

	DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = DispatchDeviceControl;

	DriverObject->DriverUnload = DriverUnload;

	MyDbgPrint("WDM Driver Loaded\n");

	return STATUS_SUCCESS;
}