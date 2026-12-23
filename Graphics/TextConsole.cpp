/**
 * @file Graphics/TextConsole.cpp
 * @author LinhengXilan
 * @version 0.0.0.10
 * @date 2026-12-23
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

	mCursorVisible = true;
	DrawCursor();
}

uint32 TextConsole::GetForegroundColor() const
{
	return mForeground;
}

uint32 TextConsole::GetBackgroundColor() const
{
	return mBackground;
}

void TextConsole::SetColor(uint32 foreground, uint32 background)
{
	EraseCursor();
	mForeground = foreground;
	mBackground = background;
	DrawCursor();
}

void TextConsole::SetForegroundColor(uint32 foreground)
{
	EraseCursor();
	mForeground = foreground;
	DrawCursor();
}

void TextConsole::SetBackgroundColor(uint32 background)
{
	EraseCursor();
	mBackground = background;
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
		if (mCursorX >= mColumns)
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
}

void TextConsole::DrawCursor()
{
	if (!mCursorVisible || mCursorX >= mColumns || mCursorY >= mRows)
	{
		return;
	}
	mFrameBuffer->DrawRect(mCursorX * CONSOLE_FONT_WIDTH, mCursorY * CONSOLE_FONT_HEIGHT, CONSOLE_CURSOR_WIDTH, CONSOLE_CURSOR_HEIGHT, mForeground);
}

void TextConsole::EraseCursor()
{
	if (!mCursorVisible || mCursorX >= mColumns || mCursorY >= mRows)
	{
		return;
	}
	mFrameBuffer->DrawRect(mCursorX * CONSOLE_FONT_WIDTH, mCursorY * CONSOLE_FONT_HEIGHT, CONSOLE_CURSOR_WIDTH, CONSOLE_CURSOR_HEIGHT, mBackground);
}

/* vvv private vvv */

void TextConsole::Scroll()
{
	mFrameBuffer->ScrollUp(CONSOLE_FONT_HEIGHT);
	mFrameBuffer->DrawRect(0, (mRows - 1) * CONSOLE_FONT_HEIGHT, mColumns * CONSOLE_FONT_WIDTH, CONSOLE_FONT_HEIGHT, mBackground);
	mCursorY = mRows - 1;
}

void TextConsole::PrintFormat(const char8* format)
{
	Print(format);
}

void TextConsole::PrintValue(bool value)
{
	Print(value ? "true" : "false");
}

void TextConsole::PrintValue(char8 value)
{
	PutChar(value);
}

void TextConsole::PrintValue(const char8* value)
{
	Print(value == nullptr ? "(null)" : value);
}

void TextConsole::PrintValue(int8 value)
{
	PrintInt(value);
}

void TextConsole::PrintValue(int16 value)
{
	PrintInt(value);
}

void TextConsole::PrintValue(int32 value)
{
	PrintInt(value);
}

void TextConsole::PrintValue(int64 value)
{
	PrintInt(value);
}

void TextConsole::PrintValue(uint8 value)
{
	PrintUint(value);
}

void TextConsole::PrintValue(uint16 value)
{
	PrintUint(value);
}

void TextConsole::PrintValue(uint32 value)
{
	PrintUint(value);
}

void TextConsole::PrintValue(uint64 value)
{
	PrintUint(value);
}

void TextConsole::PrintValue(long value)
{
	PrintInt(value);
}

void TextConsole::PrintValue(unsigned long value)
{
	PrintUint(value);
}

void TextConsole::PrintInt(int64 value)
{
	if (value < 0)
	{
		PutChar('-');
		PrintUint(0 - static_cast<uint64>(value));
	}
	else
	{
		PrintUint(static_cast<uint64>(value));
	}
}

void TextConsole::PrintUint(uint64 value)
{
	char8 buffer[20];          /* uint64 最大 20 位十进制 */
	uint32 index = 0;

	do
	{
		buffer[index++] = static_cast<char8>('0' + value % 10);
		value /= 10;
	} while (value != 0);

	while (index > 0)
	{
		PutChar(buffer[--index]);
	}
}