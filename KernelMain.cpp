/**
 * @file KernelMain.cpp
 * @author LinhengXilan
 * @version 0.0.0.10
 * @date 2026-12-23
 */

#include <Boot/BootInfo.h>
#include <Cpu.h>
#include <Graphics/FrameBuffer.h>
#include <Graphics/TextConsole.h>
#include <Logger.h>

int KernelMain(const BootInfo* bootInfo)
{
	DisableInterrupt();

	FrameBuffer frameBuffer;
	frameBuffer.Initialize(bootInfo->graphics);

	TextConsole console;
	console.Initialize(frameBuffer, 0xFFFFFF, 0);
	console.Clear();
	console.Print("Hello Canalotos!\n");

	Logger::Initialize(console);
	Logger::Log(LogLevel::Error, "Error");
	Logger::Log(LogLevel::Warning, "Warning");
	Logger::Log(LogLevel::Info, "Info");
	Logger::Log(LogLevel::Debug, "Debug");

	console.Print("dec={} hex={} str={} c={} bool={}\n", 123, 0xDEADBEEF, "hello", 'A', true);


	while (true)
	{
		
	}
	return 0;
}