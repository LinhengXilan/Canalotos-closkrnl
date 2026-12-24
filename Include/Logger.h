/**
 * @file Include/Logger.h
 * @author LinhengXilan
 * @version 0.0.0.10
 * @date 2026-12-23
 */

#ifndef __LOGGER_H__
#define __LOGGER_H__

#include <Graphics/TextConsole.h>

enum class LogLevel : uint8
{
	Error,
	Warning,
	Info,
	Debug
};

class Logger
{
public:
	static void Initialize(TextConsole& console);
	static void Log(LogLevel level, const char8* message);

private:
	static TextConsole* sConsole;
};

#endif