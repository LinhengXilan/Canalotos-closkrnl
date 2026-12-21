/**
 * @file Graphics/TextConsole.cpp
 * @author LinhengXilan
 * @version 0.0.0.9
 * @date 2026-12-21
 */

#include <Graphics/TextConsole.h>

void TextConsole::Initialize(FrameBuffer& frameBuffer, uint32 foreground, uint32 background)
{
	mFrameBuffer = &frameBuffer;mColumns = frameBuffer.GetWidth() / CONSOLE_FONT_WIDTH;
	mRows = frameBuffer.GetHeight() / CONSOLE_FONT_HEIGHT;
	mForeground = foreground;
	mBackground = background;
	mCursorX = 0;
	mCursorY = 0;

	oCursorVisiable = true;
	DrawCursor();
}

void TextConsole::Clear()
{
	mFrameBuffer->Clear(mBackground);
	mCursorX = 0;
	mCursorY = 0;
	DrawCursor();
}

void TextConsole::PutChar(char8 c)
{
	EraseCursor();
	switch (c)
	{
	case '\r':
	case '\n':
		mCursorX = 0;
		mCursorY++;
		break;
	default:
		mFrameBuffer->DrawChar(mCursorX * CONSOLE_FONT_WIDTH, mCursorY * CONSOLE_FONT_HEIGHT, c, mForeground, mBackground);
		mCursorX++;
		if (mCursorX > mColumns)
		{
			mCursorX = 0;
			mCursorY++;
		}
	}
	if (mCursorY >= mRows)
	{
		Scroll();
	}
	DrawCursor();
}

void TextConsole::Print(const char8* text)
{
	if (text == nullptr)
	{
		return;
	}
	while (*text != '\0')
	{
		PutChar(*text);
		text++;
	}
	DrawCursor();
}

void TextConsole::DrawCursor()
{
	if (!oCursorVisiable || mCursorX >= mColumns || mCursorY >= mRows)
	{
		return;
	}
	mFrameBuffer->DrawRect(mCursorX * CONSOLE_FONT_WIDTH, mCursorY * CONSOLE_FONT_HEIGHT, CONSOLE_CURSOR_WIDTH, CONSOLE_CURSOR_HEIGHT, mForeground);
}

void TextConsole::EraseCursor()
{
	mFrameBuffer->DrawRect(mCursorX * CONSOLE_FONT_WIDTH, mCursorY * CONSOLE_FONT_HEIGHT, CONSOLE_CURSOR_WIDTH, CONSOLE_CURSOR_HEIGHT, mBackground);
}

/* vvv private vvv */

void TextConsole::Scroll()
{
	mFrameBuffer->ScrollUp(CONSOLE_FONT_HEIGHT);
	mFrameBuffer->DrawRect(0, (mRows - 1) * CONSOLE_FONT_HEIGHT, mColumns * CONSOLE_FONT_WIDTH, CONSOLE_FONT_HEIGHT, mBackground);
	mCursorY = mRows - 1;
}