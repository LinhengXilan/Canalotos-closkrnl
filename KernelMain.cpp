/**
 * @file KernelMain.cpp
 * @author LinhengXilan
 * @version 0.0.0.6
 * @date 2026-12-19
 */

#include <Boot/BootInfo.h>
#include <Cpu.h>
#include <Graphics/FrameBuffer.h>

int KernelMain(const BootInfo* bootInfo)
{
	DisableInterrupt();

	FrameBuffer frameBuffer;
	frameBuffer.Initialize(bootInfo->graphics);
	frameBuffer.Clear(0x000000);
	frameBuffer.DrawRect(0, 0, 100, 100, 0xFFDDBB);

	while (true)
	{
		
	}
	return 0;
}