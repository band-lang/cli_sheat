// Connect system lib kernel32.lib
#pragma comment(lib, "kernel32.lib")
#include "process.h" // Import windows.h, stdbool.h, stdint.h
#include <TlHelp32.h> // Toolhelp for work with process in windows
#include <string.h> // Tool for work with strings in C language


DWORD get_process_id(const wchar_t* process_name) {
	// Type DWORD is analogue unsigned long from linux
	DWORD pid = 0;
	// Snapshot of all process in system
	// Type handle is a pointer to any system object in Windows
	HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

	// If snapshot realy created
	if (snapshot != INVALID_HANDLE_VALUE) {
		// Create structure for description of windows process
		PROCESSENTRY32W entry;
		entry.dwSize = sizeof(PROCESSENTRY32W);

		if (Process32FirstW(snapshot, &entry)) {
			do {
				// wcscmp - analogue of strcmp for wide-strings
				// If the Windows process name matches the provided name
				if (wcscmp(entry.szExeFile, process_name) == 0) {
					pid = entry.th32ProcessID;
					break;
				}
			} while (Process32NextW(snapshot, &entry));
		}
		// Close snapshot
		CloseHandle(snapshot);
	}
	return pid;
}


uintptr_t get_module_base_address(DWORD pid, const wchar_t* process_name) {
	uintptr_t base_address = 0;
	// Snapshot of modules current process
	// OR it is needed to take a snapshot of 32-bit and 64-bit modules.
	HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
	
	if (snapshot != INVALID_HANDLE_VALUE) {
		MODULEENTRY32W entry;
		entry.dwSize = sizeof(MODULEENTRY32W);

		if (Module32FirstW(snapshot, &entry)) {
			do {
				if (wcscmp(entry.szModule, process_name) == 0) {
					base_address = (uintptr_t)entry.modBaseAddr;
					break;
				}
			} while (Module32NextW(snapshot, &entry));
		}
		CloseHandle(snapshot);
	}
	return base_address;
}


bool init_game_process(game_process_t* game, const wchar_t* process_name) {
	if (!game || !process_name) return false;

	// Find PID
	game->pid = get_process_id(process_name);
	if (game->pid == 0) return false;

	// Open process
	game->handle = OpenProcess(PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION, FALSE, game->pid);
	if (game->handle == NULL) return false;

	// Get base address
	game->base_address = get_module_base_address(game->pid, process_name);
	if (game->base_address == 0) {
		CloseHandle(game->handle);
		game->handle = NULL;
		return false;
	}

	return true;
}


void close_game_process(game_process_t* game) {
	if (game && game->handle) {
		CloseHandle(game->handle);
		game->handle = NULL;
	}
}