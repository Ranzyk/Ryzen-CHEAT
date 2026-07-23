#pragma once

#ifndef RYZEN_DRIVER_H
#define RYZEN_DRIVER_H

#include <ntddk.h>
#include <ntdef.h>
#include <wdm.h>

// IOCTL коды для общения с драйвером
#define IOCTL_READ_MEMORY  CTL_CODE(FILE_DEVICE_UNKNOWN, 0x800, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_WRITE_MEMORY CTL_CODE(FILE_DEVICE_UNKNOWN, 0x801, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_GET_PID      CTL_CODE(FILE_DEVICE_UNKNOWN, 0x802, METHOD_BUFFERED, FILE_ANY_ACCESS)
#define IOCTL_GET_BASE     CTL_CODE(FILE_DEVICE_UNKNOWN, 0x803, METHOD_BUFFERED, FILE_ANY_ACCESS)

// Структура запроса памяти
typedef struct _MEMORY_REQUEST {
    HANDLE ProcessId;      // PID процесса
    PVOID Address;         // Адрес для чтения/записи
    PVOID Buffer;          // Буфер для данных
    SIZE_T Size;           // Размер данных
    BOOLEAN Write;         // TRUE = запись, FALSE = чтение
} MEMORY_REQUEST, *PMEMORY_REQUEST;

// Структура для получения базового адреса модуля
typedef struct _BASE_REQUEST {
    HANDLE ProcessId;
    WCHAR ModuleName[64];
    PVOID BaseAddress;
} BASE_REQUEST, *PBASE_REQUEST;

// Прототипы функций
NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath);
VOID DriverUnload(PDRIVER_OBJECT DriverObject);
NTSTATUS DeviceControl(PDEVICE_OBJECT DeviceObject, PIRP Irp);

// Глобальные переменные
extern PDEVICE_OBJECT g_DeviceObject;
extern UNICODE_STRING g_DevName;
extern UNICODE_STRING g_SymLink;

#endif // RYZEN_DRIVER_H