/**
 * @file Logger.cpp
 * @author LinhengXilan
 * @version 0.0.0.10
 * @date 2026-12-23
 */

#include <Logger.h>

TextConsole* Logger::sConsole = nullptr;

void Logger::Initialize(TextConsole& console)
{
	sConsole = &console;
}

void Logger::Log(LogLevel level, const char8* message)
{
	if (sConsole == nullptr || message == nullptr)
	{
		return;
	}

	uint32 foreground = 0;
	const char8* tag = "";
	switch (level)
	{
	case LogLevel::Debug:
		foreground = 0x00808080;
		tag = "DEBUG";
		break;
	case LogLevel::Info:
		foreground = 0x00FFFFFF;
		tag = "INFO";
		break;
	case LogLevel::Warning:
		foreground = 0x00FFFF00;
		tag = "WARNING";
		break;
	case LogLevel::Error:
		foreground = 0x00FF0000;
		tag = "ERROR";
		break;
	}

	const uint32 oldForeground = sConsole->GetForegroundColor();
	const uint32 oldBackground = sConsole->GetBackgroundColor();

	sConsole->SetColor(foreground, oldBackground);
	sConsole->Print("[");
	sConsole->Print(tag);
	sConsole->Print("] ");
	sConsole->Print(message);
	sConsole->Print("\n");
	sConsole->SetColor(oldForeground, oldBackground);
}