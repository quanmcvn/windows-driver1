#include <windows.h>
#include <stdio.h>
#pragma comment(lib, "Advapi32.lib")

int _cdecl main(int argc, char* argv[]) {
	if (argc < 2) {
		printf("usage: %s driver.sys", argv[0]);
		return 1;
	}
	HANDLE hSCManager;
	HANDLE hService;
	SERVICE_STATUS ss;

	hSCManager = OpenSCManagerA(NULL, NULL, SC_MANAGER_CREATE_SERVICE);

	printf("loading\n");

	if (hSCManager) {
		printf("creating service\n");

		hService = CreateServiceA(hSCManager, "MyDriver1", "MyDriver1",
		                          SERVICE_START | DELETE | SERVICE_STOP, SERVICE_KERNEL_DRIVER,
		                          SERVICE_DEMAND_START, SERVICE_ERROR_IGNORE, argv[1], NULL, NULL,
		                          NULL, NULL, NULL);

		if (!hService) {
			hService = OpenServiceA(hSCManager, "MyDriver1", SERVICE_START | DELETE | SERVICE_STOP);
		}

		if (hService) {
			printf("starting service");

			StartService(hService, 0, NULL);
			printf("press Enter to close service\r\n");
			getchar();
			ControlService(hService, SERVICE_CONTROL_STOP, &ss);

			CloseServiceHandle(hService);

			DeleteService(hService);
		}

		CloseServiceHandle(hSCManager);
	}

	return 0;
}
