#pragma once

#include "CoreMinimal.h"
#include "VoxelCore/VoxelCoordinate.h"
#include "ChunkColumn.h"

namespace Voxel
{
	class FVoxelWorld
	{
	public:
		void EnsureColumn(FIntPoint ColumnCoord)
		{
			Columns.FindOrAdd(ColumnCoord);
		}
		
		EBlockType GetBlockType(const FIntVector WorldBlockCoord) const
		{
			if (WorldBlockCoord.Z < 0 || WorldBlockCoord.Z >= WorldHeightInBlocks)
				return EBlockType::Air;
			
			const FBlockAddress Address = ResolveBlockAddress(WorldBlockCoord);
			
			const FChunkColumn* Column = Columns.Find(Address.ColumnCoord);
			if (!Column)
				return Voxel::EBlockType::Air;
			
			return Column->GetSection(Address.SectionIndex).GetBlockType(Address.LocalBlockCoord);
		}

		const FChunkSection* FindSection(const FIntVector SectionCoord) const
		{
			if (SectionCoord.Z < 0 || SectionCoord.Z >= SectionsPerColumn)
				return nullptr;
			
			const FIntPoint ColumnCoord(SectionCoord.X, SectionCoord.Y);
			const FChunkColumn* Column = Columns.Find(ColumnCoord);
			if (!Column)
			{
				return nullptr;
			}
			
			return &Column->GetSection(SectionCoord.Z);
		}
		
		bool TrySetBlockType(const FIntVector WorldBlockCoord, const Voxel::EBlockType BlockType)
		{
			if (WorldBlockCoord.Z < 0 || WorldBlockCoord.Z >= WorldHeightInBlocks)
				return false;
			
			const FBlockAddress Address = ResolveBlockAddress(WorldBlockCoord);
			
			FChunkColumn* Column = Columns.Find(Address.ColumnCoord);
			if (!Column)
			{
				return false;
			}
			
			FChunkSection& Section = Column->GetSection(Address.SectionIndex);
			
			if (Section.GetBlockType(Address.LocalBlockCoord) == BlockType)
				return false;

			Section.SetBlockType(Address.LocalBlockCoord, BlockType);
			return true;
		}
		
	private:
		TMap<FIntPoint, FChunkColumn> Columns;
	};
}
