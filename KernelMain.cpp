/**
 * @file KernelMain.cpp
 * @author LinhengXilan
 * @version 0.0.0.11
 * @date 2026-12-24
 */

#include <Boot/BootInfo.h>
#include <Cpu.h>
#include <Graphics/FrameBuffer.h>
#include <Graphics/TextConsole.h>
#include <Logger.h>

int KernelMain(const BootInfo* bootInfo)
{
	DisableInterrupt();

	FrameBuffer frameBuffer{};
	frameBuffer.Initialize(bootInfo->graphics);

	TextConsole console{};
	console.Initialize(frameBuffer, 0xFFFFFF, 0);
	console.Clear();
	console.Print("Hello Canalotos!\n");

	Logger::Initialize(console);
	Logger::Log(LogLevel::Error, "Error");
	Logger::Log(LogLevel::Warning, "Warning");
	Logger::Log(LogLevel::Info, "Info");
	Logger::Log(LogLevel::Debug, "Debug");

	console.Print("dec={} hex={} str={} c={} bool={}\n", 123, 0xDEADBEEF, "hello", 'A', true);
	console.Print("hex={:x} upper={:X} bin={:b} oct={:o} pad={:08x}\n", 0xDEADBEEF, 0xDEADBEEF, 0b10101, 0755, 0x1A3);
	console.Print("zero fill : {:08}; space fill : {:8}\n", -12345, -12345);


	while (true)
	{
		
	}
	return 0;
}