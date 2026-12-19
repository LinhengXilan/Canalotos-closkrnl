/**
 * @file Library/string.cpp
 * @author LinhengXilan
 * @version 0.0.0.6
 * @date 2026-12-19
 */

#include <Library/string.h>

extern "C"
{
#pragma function(memset)
	void* memset(void* dest, int ch, size_t count)
	{
		char* str = static_cast<char*>(dest);
		for (size_t i = 0; i < count; i++)
		{
			str[i] = ch;
		}
		return dest;
	}
}