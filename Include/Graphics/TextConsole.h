/**
 * @file Include/Graphics/TextConsole.h
 * @author LinhengXilan
 * @version 0.0.0.11
 * @date 2026-12-24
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
	struct FormatSpec
	{
		uint8 base = 10;
		char8 fill = ' ';
		uint16 width = 0;
	};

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
	/**
	 * @brief 仿照std::print打印格式化字符串\n
	 *        目前支持:
	 *         \verbatim
	 *            {:0} : 将填充字符变为'0'\n
	 *            {:[0...9]} : 控制填充宽度\n
	 *            {:b} : 打印二进制\n
	 *            {:o} : 打印八进制\n
	 *            {:x} : 打印十六进制
	 *            \endverbatim
	 * @param format 格式化字符串
	 * @param args 参数
	 */
	template <typename... Args>
	void Print(const char8* format, const Args&... args);

private:
	void PrintFormat(const char8* format);
	template <typename Type, typename... Args>
	void PrintFormat(const char8* format, const Type& value, const Args&... rest);
	void PrintValue(bool value, const FormatSpec& spec);
	void PrintValue(char8 value, const FormatSpec& spec);
	void PrintValue(const char8* value, const FormatSpec& spec);
	void PrintValue(int8 value, const FormatSpec& spec);
	void PrintValue(int16 value, const FormatSpec& spec);
	void PrintValue(int32 value, const FormatSpec& spec);
	void PrintValue(int64 value, const FormatSpec& spec);
	void PrintValue(uint8 value, const FormatSpec& spec);
	void PrintValue(uint16 value, const FormatSpec& spec);
	void PrintValue(uint32 value, const FormatSpec& spec);
	void PrintValue(uint64 value, const FormatSpec& spec);
	void PrintValue(long value, const FormatSpec& spec);
	void PrintValue(unsigned long value, const FormatSpec& spec);
	template <typename Type>
	void PrintSigned(Type value, const FormatSpec& spec);
	void PrintUint(uint64 value, const FormatSpec& spec);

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
		if (*format != '{')
		{
			PutChar(*format++);
			continue;
		}
		
		const char8* cursor = format + 1;
		FormatSpec spec;
		if (*cursor == ':')
		{
			cursor++;
			while (*cursor != '}' && *cursor != '\0')
			{
				switch (*cursor)
				{
				case '0':
					if (spec.width == 0 && spec.fill == ' ')
					{
						spec.fill = '0';
						break;
					}
				case '1':
				case '2':
				case '3':
				case '4':
				case '5':
				case '6':
				case '7':
				case '8':
				case '9':
					spec.width = spec.width * 10 + static_cast<uint32>(*cursor - '0');
					break;
				case 'b':
					spec.base = 2;
					break;
				case 'o':
					spec.base = 8;
					break;
				case 'x':
					spec.base = 16;
					break;
				default:
					break;
				}
				cursor++;  
			}
		}

		if (*cursor == '}')
		{
			PrintValue(value, spec);
			PrintFormat(cursor + 1, rest...);
			return;
		}
		PutChar(*format++);
	}
}

template <typename Type>
void TextConsole::PrintSigned(Type value, const FormatSpec& spec)
{
	if (spec.base == 10)
	{
		if (value < 0)
		{
			const uint64 magnitude = 0 - static_cast<uint64>(value);

			uint32 digitCount = 1;
			for (uint64 v = magnitude; v >= 10; v /= 10)
			{
				digitCount++;
			}

			const uint32 total = digitCount + 1;   /* 数字 + 负号 */
			const uint32 pad = spec.width > total ? static_cast<uint32>(spec.width) - total : 0;

			if (spec.fill == '0')
			{
				PutChar('-');
				for (uint32 i = 0; i < pad; i++)
				{
					PutChar('0');
				}
			}
			else
			{
				for (uint32 i = 0; i < pad; i++)
				{
					PutChar(spec.fill);
				}
				PutChar('-');
			}

			FormatSpec adjusted = spec;
			adjusted.width = 0;          /* 宽度已在上面处理 */
			PrintUint(magnitude, adjusted);
		}
		else
		{
			PrintUint(static_cast<uint64>(value), spec);
		}
		return;
	}

	/* b/o/x：按实参宽度取补码位模式 */
	uint64 bits = static_cast<uint64>(value);
	constexpr uint32 bitCount = sizeof(Type) * 8;
	if constexpr (bitCount < 64)
	{
		bits &= (static_cast<uint64>(1) << bitCount) - 1;
	}
	PrintUint(bits, spec);
}

#endif