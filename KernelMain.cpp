/**
 * @file KernelMain.cpp
 * @author LinhengXilan
 * @version 0.0.0.7
 * @date 2026-12-20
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
	const char8 text[] = "Canalotos";
	uint32 x = 0;
	for (uint32 i = 0; text[i] != '\0'; i++)
	{
		frameBuffer.DrawChar(x, 200, text[i], 0xFFFFFF, 0);
		x += 8;
	}

	while (true)
	{
		
	}
	return 0;
}