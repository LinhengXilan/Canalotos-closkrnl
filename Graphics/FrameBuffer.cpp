/**
 * @file Graphics/FrameBuffer.cpp
 * @author LinhengXilan
 * @version 0.0.0.11
 * @date 2026-12-24
 */

#include <Graphics/FrameBuffer.h>
#include <Font.h>

void FrameBuffer::Initialize(const GraphicsInfo& graphics)
{
	mFrameBuffer = reinterpret_cast<uint32*>(graphics.frameBufferBase);
	mWidth = graphics.width;
	mHeight = graphics.height;
	mStride = graphics.stride;
	mFormat = graphics.format;
}

uint32 FrameBuffer::GetWidth() const
{
	return mWidth;
}

uint32 FrameBuffer::GetHeight() const
{
	return mHeight;
}

void FrameBuffer::Clear(uint32 rgb)
{
	for (uint32 y = 0; y < mHeight; y++)
	{
		uint32* row = mFrameBuffer + y * mStride;
		for (uint32 x = 0; x < mWidth; x++)
		{
			row[x] = RgbToPixel(rgb);
		}
	}
}

void FrameBuffer::DrawPixel(uint32 x, uint32 y, uint32 rgb)
{
	if (x >= mWidth || y >= mHeight)
	{
		return;
	}

	mFrameBuffer[y * mStride + x] = RgbToPixel(rgb);
}

void FrameBuffer::DrawRect(uint32 x, uint32 y, uint32 width, uint32 height, uint32 rgb)
{
	if (x >= mWidth || y >= mHeight)
	{
		return;
	}

	if (width > mWidth - x)
	{
		width = mWidth - x;
	}
	if (height > mHeight - y)
	{
		height = mHeight - y;
	}

	const uint32 pixel = RgbToPixel(rgb);
	for (uint32 i = 0; i < height; i++)
	{
		for (uint32 j = 0; j < width; j++)
		{
			uint32* row = mFrameBuffer + (y + i) * mStride;
			row[x + j] = pixel;
		}
	}
}

void FrameBuffer::DrawChar(uint32 x, uint32 y, char8 c, uint32 foreground, uint32 background)
{
	if (x > mWidth || y > mHeight)
	{
		return;
	}

	const uint32 foreColor = RgbToPixel(foreground);
	const uint32 backColor = RgbToPixel(background);
	const uint8* font = Font8x16[static_cast<uint8>(c)];

	for (uint32 i = 0; i < 16; i++)
	{
		uint32 dy = y + i;
		if (dy >= mHeight)
		{
			break;
		}
		uint32 byte = font[i];
		uint32* row = mFrameBuffer + dy * mStride;
		for (uint32 j = 0; j < 8; j++)
		{
			uint32 dx = x + j;
			if (dx >= mWidth)
			{
				break;
			}
			row[dx] = byte & (0x80u >> j) ? foreColor : backColor;
		}
	}
}

void FrameBuffer::ScrollUp(uint32 height)
{
	if (height > mHeight)
	{
		return;
	}

	for (uint32 y = height; y < mHeight; y++)
	{
		uint32* destination = mFrameBuffer + (y - height) * mStride;
		uint32* source = mFrameBuffer + y * mStride;
		for (uint32 x = 0; x < mWidth; x++)
		{
			destination[x] = source[x];
		}
	}
}

/* vvv private vvv */

uint32 FrameBuffer::RgbToPixel(uint32 rgb) const
{
	switch (mFormat)
	{
	case PixelFormat::PixelBlueGreenRedReserved8BitPerColor:
		return rgb;
	case PixelFormat::PixelRedGreenBlueReserved8BitPerColor:
		return ((rgb & 0x000000FF) << 16) | (rgb & 0x0000FF00) | ((rgb & 0x00FF0000) >> 16);
	default:
		return rgb;
	}
}