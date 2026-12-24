/**
 * @file Graphics/TextConsole.cpp
 * @author LinhengXilan
 * @version 0.0.0.11
 * @date 2026-12-24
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
	mFrameBuffer->DrawRect(0, (mRows - 1) * CONSOLE_FONT_HEIGHT, mFrameBuffer->GetWidth(), mFrameBuffer->GetHeight() - (mRows - 1) * CONSOLE_FONT_HEIGHT, mBackground);
	mCursorY = mRows - 1;
}

void TextConsole::PrintFormat(const char8* format)
{
	Print(format);
}

void TextConsole::PrintValue(bool value, const FormatSpec& spec)
{
	Print(value ? "true" : "false");
}

void TextConsole::PrintValue(char8 value, const FormatSpec& spec)
{
	PutChar(value);
}

void TextConsole::PrintValue(const char8* value, const FormatSpec& spec)
{
	Print(value == nullptr ? "(null)" : value);
}

void TextConsole::PrintValue(int8 value, const FormatSpec& spec)
{
	PrintSigned(value, spec);
}

void TextConsole::PrintValue(int16 value, const FormatSpec& spec)
{
	PrintSigned(value, spec);
}

void TextConsole::PrintValue(int32 value, const FormatSpec& spec)
{
	PrintSigned(value, spec);
}

void TextConsole::PrintValue(int64 value, const FormatSpec& spec)
{
	PrintSigned(value, spec);
}

void TextConsole::PrintValue(uint8 value, const FormatSpec& spec)
{
	PrintUint(value, spec);
}

void TextConsole::PrintValue(uint16 value, const FormatSpec& spec)
{
	PrintUint(value, spec);
}

void TextConsole::PrintValue(uint32 value, const FormatSpec& spec)
{
	PrintUint(value, spec);
}

void TextConsole::PrintValue(uint64 value, const FormatSpec& spec)
{
	PrintUint(value, spec);
}

void TextConsole::PrintValue(long value, const FormatSpec& spec)
{
	PrintSigned(value, spec);
}

void TextConsole::PrintValue(unsigned long value, const FormatSpec& spec)
{
	PrintUint(value, spec);
}

void TextConsole::PrintUint(uint64 value, const FormatSpec& spec)
{
	char8 buffer[64];          /* uint64 最大 20 位十进制 */
	uint32 count = 0;
	const char8* digits = "0123456789ABCDEF";
	do
	{
		buffer[count++] = digits[value % spec.base];
		value /= spec.base;
	} while (value != 0);

	for (uint32 i = count; i < spec.width; i++)
	{
		PutChar(spec.fill);
	}

	while (count > 0)
	{
		PutChar(buffer[--count]);
		
	}
}