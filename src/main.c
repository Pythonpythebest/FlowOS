#include "boot.h"
#include "vga.h"
#include "kernel/kernel.h"
#include "drivers/keyboard/keyboard.h"
#include "../include/bool.h"

void start() {
	kernel_main();
	while (K_true)
	{
		
	}

}