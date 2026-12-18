/**
 * @file Include/Cpu.h
 * @author LinhengXilan
 * @version 0.0.0.5
 * @date 2026-12-18
 */

#ifndef __CPU_H__
#define __CPU_H__

namespace
{
	extern "C"
	{
		void _disable();
		void _enable();
	}
	
	#pragma intrinsic(_disable)
	#pragma intrinsic(_enable)
}

void DisableInterrupt() { _disable(); }
void EnableInterrupt() { _disable(); }

#endif