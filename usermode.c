#include <windows.h>
#include <stdio.h>
#include "public.h"

int _cdecl main(void) {
	HANDLE hFile;
	DWORD dwReturn;
	char buffer[256] = {0};

	printf("starting...\n");
	hFile = CreateFileA("\\\\.\\MyDriver1", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0,
	                    NULL);

	if (hFile) {
		WriteFile(hFile, "Hello from user mode!", sizeof("Hello from user mode!"), &dwReturn, NULL);
		ZeroMemory(buffer, sizeof(buffer));
		ReadFile(hFile, buffer, sizeof(buffer), &dwReturn, NULL);
		printf("kernel (readfile) says: %s\n", buffer);
		DeviceIoControl(hFile, IOCTL_HELLO, "Hello from user mode! but IOCTL",
		                sizeof("Hello from user mode! but IOCTL"), buffer, sizeof(buffer),
		                &dwReturn, NULL);
		printf("kernel (ioctl) says: %s\n", buffer);
		printf("\n");
		CloseHandle(hFile);
	} else {
		printf("can't open\n");
	}

	return 0;
}
