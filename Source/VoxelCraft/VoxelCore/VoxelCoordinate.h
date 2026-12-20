#pragma once

#include "CoreMinimal.h"
#include "VoxelCore/BlockTypes.h"

namespace Voxel
{
	struct FBlockAddress
	{
		FIntPoint Column;
		int32 SectionIndex;	// index in chunk cloumn
		FIntVector Local;
	};

	/*
	 *	We use this function to calculate global column and local coordinates per horizontal axis.
	 *	TODO: We can use bitwise operation to get rid of conditional branches.
	 */
	inline void SplitHorizontalAxis(const int32 World, int32& OutColumn, int32& OutLocal)
	{
		OutColumn = World / SectionSize;
		OutLocal = World % SectionSize;
		
		if (OutLocal < 0)
		{
			--OutColumn;
			OutLocal += SectionSize;
		}
	}
	
	inline FBlockAddress ResolveBlockAddress(const FIntVector WorldBlock)
	{
		FBlockAddress Address;
		SplitHorizontalAxis(WorldBlock.X, Address.Column.X, Address.Local.X);
		SplitHorizontalAxis(WorldBlock.Y, Address.Column.Y, Address.Local.Y);
		
		Address.SectionIndex = WorldBlock.Z / SectionSize;
		Address.Local.Z = WorldBlock.Z % SectionSize;
		
		return Address;
	}
	
	inline int32 ToLinearIndex(const FIntVector Local)
	{
		return Local.X + SectionSize * (Local.Y + SectionSize * Local.Z); 
	}
	
	inline bool IsInsideSection(const FIntVector Local)
	{
		return Local.X >= 0 && Local.X < SectionSize
			&& Local.Y >= 0 && Local.Y < SectionSize
			&& Local.Z >= 0 && Local.Z < SectionSize;
	}
}