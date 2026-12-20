/**
 * @file Include/Graphics/FrameBuffer.h
 * @author LinhengXilan
 * @version 0.0.0.8
 * @date 2026-12-20
 */

#ifndef __GRAPHICS_FRAMEBUFFER_H__
#define __GRAPHICS_FRAMEBUFFER_H__

#include <Boot/BootInfo.h>

class FrameBuffer
{
public:
	void Initialize(const GraphicsInfo& graphics);

public:
	uint32 GetWidth() const;
	uint32 GetHeight() const;

public:
	void Clear(uint32 rgb);
	void DrawPixel(uint32 x, uint32 y, uint32 rgb);
	void DrawRect(uint32 x, uint32 y, uint32 width, uint32 height, uint32 rgb);
	void DrawChar(uint32 x, uint32 y, char8 c, uint32 foreground, uint32 background);
	void ScrollUp(uint32 height);

private:
	uint32 RgbToPixel(uint32 rgb) const;

private:
	uint32* mFrameBuffer;
	uint32 mWidth;
	uint32 mHeight;
	uint32 mStride;
	PixelFormat mFormat;
};

#endif