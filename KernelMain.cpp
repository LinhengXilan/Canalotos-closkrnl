/**
 * @file KernelMain.cpp
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-12-20
 */

#include <Boot/BootInfo.h>
#include <Cpu.h>
#include <Graphics/FrameBuffer.h>
#include <Graphics/TextConsole.h>

int KernelMain(const BootInfo* bootInfo)
{
	DisableInterrupt();

	FrameBuffer frameBuffer;
	frameBuffer.Initialize(bootInfo->graphics);

	TextConsole console;
	console.Initialize(frameBuffer, 0xFFFFFF, 0);
	console.Clear();
	console.Print("Hello Canalotos!\n");

	while (true)
	{
		
	}
	return 0;
}