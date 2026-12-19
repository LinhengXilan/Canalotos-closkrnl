/**
 * @file Include/Cpu.h
 * @author LinhengXilan
 * @version 0.0.0.6
 * @date 2026-12-19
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

inline void DisableInterrupt() { _disable(); }
inline void EnableInterrupt() { _enable(); }

#endif