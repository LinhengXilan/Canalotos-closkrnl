/**
 * @file Include/Graphics/TextConsole.h
 * @author LinhengXilan
 * @version 0.0.0.10
 * @date 2026-12-23
 */

#ifndef __GRAPHICS_TEXTCONSOLE_H__
#define __GRAPHICS_TEXTCONSOLE_H__

#include <Graphics/FrameBuffer.h>

constexpr uint32 CONSOLE_FONT_WIDTH = 8;
constexpr uint32 CONSOLE_FONT_HEIGHT = 16;
constexpr uint32 CONSOLE_CURSOR_WIDTH = 2;
constexpr uint32 CONSOLE_CURSOR_HEIGHT = 16;

class TextConsole
{
public:
	void Initialize(FrameBuffer& frameBuffer, uint32 foreground, uint32 background);

public:
	uint32 GetForegroundColor() const;
	uint32 GetBackgroundColor() const;
	void SetColor(uint32 foreground, uint32 background);
	void SetForegroundColor(uint32 foreground);
	void SetBackgroundColor(uint32 background);

public:
	void Clear();
	void DrawCursor();
	void EraseCursor();

private:
	void Scroll();

public:
	void PutChar(char8 c);
	void Print(const char8* text);
	template <typename... Args>
	void Print(const char8* format, const Args&... args);

private:
	void PrintFormat(const char8* format);
	template <typename Type, typename... Args>
	void PrintFormat(const char8* format, const Type& value, const Args&... rest);

	void PrintValue(bool value);
	void PrintValue(char8 value);
	void PrintValue(const char8* value);

	void PrintValue(int8 value);
	void PrintValue(int16 value);
	void PrintValue(int32 value);
	void PrintValue(int64 value);
	void PrintValue(uint8 value);
	void PrintValue(uint16 value);
	void PrintValue(uint32 value);
	void PrintValue(uint64 value);
	void PrintValue(long value);
	void PrintValue(unsigned long value);

	void PrintInt(int64 value);
	void PrintUint(uint64 value);

private:
	FrameBuffer* mFrameBuffer;
	uint32 mColumns;
	uint32 mRows;
	uint32 mCursorX;
	uint32 mCursorY;
	uint32 mForeground;
	uint32 mBackground;
	bool mCursorVisible;
};

template <typename... Args>
void TextConsole::Print(const char8* format, const Args&... args)
{
	PrintFormat(format, args...);
}

template <typename Type, typename... Args>
void TextConsole::PrintFormat(const char8* format, const Type& value, const Args&... rest)
{
	while (*format != '\0')
	{
		if (format[0] == '{' && format[1] == '}')
		{
			PrintValue(value);
			PrintFormat(format + 2, rest...);
			return;
		}
		PutChar(*format++);
	}
}

#endif