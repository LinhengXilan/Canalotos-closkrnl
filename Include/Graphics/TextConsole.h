/**
 * @file Include/Graphics/TextConsole.h
 * @author LinhengXilan
 * @version 0.0.0.9
 * @date 2026-12-21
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
	void Clear();
	void PutChar(char8 c);
	void Print(const char8* text);
	void DrawCursor();
	void EraseCursor();

private:
	void Scroll();

private:
	FrameBuffer* mFrameBuffer;
	uint32 mColumns;
	uint32 mRows;
	uint32 mCursorX;
	uint32 mCursorY;
	uint32 mForeground;
	uint32 mBackground;
	bool oCursorVisiable;
};

#endif