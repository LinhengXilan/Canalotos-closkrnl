/**
 * @file BootInfo.h
 * @author LinhengXilan
 * @version 0.0.0.3
 * @date 2026-12-14
 */

#ifndef __BOOTINFO_H__
#define __BOOTINFO_H__

#include <Types.h>

struct MemoryDescriptor
{
	uint32 Type; ///< 内存区域的类型。
	///< EFI_MEMORY_TYPE类型在AllocatePages()函数说明中定义。
	uint32 Reserved0;
	phyaddr PhysicalStart; ///< 内存区域中第一个字节的物理地址。\n
	///< PhysicalStart必须对齐到4KB边界，且不得高于0xFFFFFFFFFFFFF000。\n
	///< EFI_PHYSICAL_ADDRESS类型在AllocatePages()函数说明中定义。
	viraddr VirtualStart; ///< 内存区域中第一个字节的虚拟地址。\n
	///< VirtualStart必须在4KiB边界上对齐，并且不得高于0xFFFFFFFFFFFFF000。
	uint64 NumberOfPages; ///< 内存区域中4 KiB页的数量。\n
	///< NumberOfPages不得为0，也不得为任何表示起始地址（物理或虚拟）高于0xFFFFFFFFFFFFF000的内存页的值。
	uint64 Attribute; ///< 内存区域的属性，描述该内存区域的能力位掩码，而不一定是该内存区域当前的设置。
	uint64 Reserved1;
};

struct MemoryInfo
{
	MemoryDescriptor* map;
	uint64 mapSize;
	uint64 mapKey;
	uint64 descSize;
	uint32 descVersion;
};

struct BootInfo
{
	MemoryInfo memory;
};

#endif