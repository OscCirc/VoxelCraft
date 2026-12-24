#pragma once

#include "CoreMinimal.h"
#include "VoxelCore/BlockTypes.h"

namespace Voxel
{
	// Coordinates identify grid cells or vertices. Positions are measured in UE centimeters.
	struct FBlockAddress
	{
		FIntPoint ColumnCoord;
		int32 SectionIndex; // Vertical index within the column.
		FIntVector LocalBlockCoord;

		FIntVector GetSectionCoord() const
		{
			return FIntVector(ColumnCoord.X, ColumnCoord.Y, SectionIndex);
		}
	};

	// Floor division keeps the local block coordinate non-negative for negative world coordinates.
	// TODO: We can use bitwise operations to remove the conditional branch.
	inline void SplitHorizontalAxis(const int32 WorldBlockCoord, int32& OutColumnCoord, int32& OutLocalBlockCoord)
	{
		OutColumnCoord = WorldBlockCoord / SectionSizeInBlocks;
		OutLocalBlockCoord = WorldBlockCoord % SectionSizeInBlocks;
		
		if (OutLocalBlockCoord < 0)
		{
			--OutColumnCoord;
			OutLocalBlockCoord += SectionSizeInBlocks;
		}
	}
	
	inline FBlockAddress ResolveBlockAddress(const FIntVector WorldBlockCoord)
	{
		FBlockAddress Address;
		SplitHorizontalAxis(WorldBlockCoord.X, Address.ColumnCoord.X, Address.LocalBlockCoord.X);
		SplitHorizontalAxis(WorldBlockCoord.Y, Address.ColumnCoord.Y, Address.LocalBlockCoord.Y);
		
		Address.SectionIndex = WorldBlockCoord.Z / SectionSizeInBlocks;
		Address.LocalBlockCoord.Z = WorldBlockCoord.Z % SectionSizeInBlocks;
		
		return Address;
	}
	
	inline int32 ToLinearIndex(const FIntVector LocalBlockCoord)
	{
		return LocalBlockCoord.X + SectionSizeInBlocks * (LocalBlockCoord.Y + SectionSizeInBlocks * LocalBlockCoord.Z);
	}
	
	inline bool IsInsideSection(const FIntVector LocalBlockCoord)
	{
		return LocalBlockCoord.X >= 0 && LocalBlockCoord.X < SectionSizeInBlocks
			&& LocalBlockCoord.Y >= 0 && LocalBlockCoord.Y < SectionSizeInBlocks
			&& LocalBlockCoord.Z >= 0 && LocalBlockCoord.Z < SectionSizeInBlocks;
	}
}
