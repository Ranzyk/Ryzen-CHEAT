#include <ntddk.h>
#include <ntdef.h>

#define IOCTL_READ_MEMORY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_WRITE_MEMORY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x801, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_GET_PID CTL_CODE(FILE_DEVICE_UNKNOWN, 0x802, METHOD_BUFFERED, FILE_ANY_ACCESS)

typedef struct _MEMORY_REQUEST {
    HANDLE ProcessId;
    PVOID Address;
    PVOID Buffer;
    SIZE_T Size;
    BOOLEAN Write;
} MEMORY_REQUEST, *PMEMORY_REQUEST;

PDEVICE_OBJECT g_DeviceObject = NULL;
UNICODE_STRING g_DevName = RTL_CONSTANT_STRING(L"\\Device\\RyzenVAC");
UNICODE_STRING g_SymLink = RTL_CONSTANT_STRING(L"\\DosDevices\\RyzenVAC");

NTSTATUS KernelReadMemory(HANDLE pid, PVOID address, PVOID buffer, SIZE_T size) {
    PEPROCESS process;
    KAPC_STATE apcState;
    NTSTATUS status = STATUS_SUCCESS;
    
    status = PsLookupProcessByProcessId(pid, &process);
    if (!NT_SUCCESS(status)) return status;
    
    KeStackAttachProcess(process, &apcState);
    
    __try {
        ProbeForRead(address, size, sizeof(UCHAR));
        RtlCopyMemory(buffer, address, size);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        status = STATUS_ACCESS_VIOLATION;
    }
    
    KeUnstackDetachProcess(&apcState);
    ObDereferenceObject(process);
    return status;
}

NTSTATUS DeviceControl(PDEVICE_OBJECT DeviceObject, PIRP Irp) {
    PIO_STACK_LOCATION stack = IoGetCurrentIrpStackLocation(Irp);
    ULONG code = stack->Parameters.DeviceIoControl.IoControlCode;
    PVOID inputBuffer = Irp->AssociatedIrp.SystemBuffer;
    ULONG inputSize = stack->Parameters.DeviceIoControl.InputBufferLength;
    NTSTATUS status = STATUS_SUCCESS;
    
    switch (code) {
        case IOCTL_READ_MEMORY: {
            PMEMORY_REQUEST req = (PMEMORY_REQUEST)inputBuffer;
            if (inputSize < sizeof(MEMORY_REQUEST)) {
                status = STATUS_INVALID_PARAMETER;
                break;
            }
            status = KernelReadMemory(req->ProcessId, req->Address, req->Buffer, req->Size);
            break;
        }
        default:
            status = STATUS_INVALID_DEVICE_REQUEST;
    }
    
    Irp->IoStatus.Status = status;
    Irp->IoStatus.Information = 0;
    IoCompleteRequest(Irp, IO_NO_INCREMENT);
    return status;
}

NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath) {
    NTSTATUS status;
    
    status = IoCreateDevice(DriverObject, 0, &g_DevName, FILE_DEVICE_UNKNOWN, 0, FALSE, &g_DeviceObject);
    if (!NT_SUCCESS(status)) return status;
    
    status = IoCreateSymbolicLink(&g_SymLink, &g_DevName);
    if (!NT_SUCCESS(status)) {
        IoDeleteDevice(g_DeviceObject);
        return status;
    }
    
    DriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = DeviceControl;
    DriverObject->DriverUnload = DriverUnload;
    
    return STATUS_SUCCESS;
}

VOID DriverUnload(PDRIVER_OBJECT DriverObject) {
    if (g_DeviceObject) {
        IoDeleteSymbolicLink(&g_SymLink);
        IoDeleteDevice(g_DeviceObject);
    }
}