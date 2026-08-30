#ifndef PROCESS_H
#define PROCESS_H

#include "windows.h"
#include "stdbool.h"
#include "stdint.h"

// Sturuct for process information
typedef struct {
	DWORD pid;
	HANDLE handle;
	uintptr_t base_address;
} game_process_t;

// Fuction to find PID by name of process
DWORD get_process_id(const wchar_t* process_name);

// Function to find base address of module by him name in process
uintptr_t get_module_base_address(DWORD pid, const wchar_t* process_name);

// Initialize all struct
bool init_game_process(game_process_t* game, const wchar_t* process_name);

// Close descriptors and clear struct
void close_game_process(game_process_t* game);

#endif