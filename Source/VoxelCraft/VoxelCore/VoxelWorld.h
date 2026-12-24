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
		
		EBlockType GetBlockType(const FIntVector WorldPosition) const
		{
			if (WorldPosition.Z < 0 || WorldPosition.Z >= WorldHeight)
				return EBlockType::Air;
			
			const FBlockAddress Address = ResolveBlockAddress(WorldPosition);
			
			const FChunkColumn* Column = Columns.Find(Address.Column);
			if (!Column)
				return Voxel::EBlockType::Air;
			
			return Column->GetSection(Address.SectionIndex).GetBlockType(Address.Local);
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
		
		bool TrySetBlockType(const FIntVector BlockCoord, const Voxel::EBlockType BlockType)
		{
			if (BlockCoord.Z < 0 || BlockCoord.Z >= WorldHeight)
				return false;
			
			const FBlockAddress Address = ResolveBlockAddress(BlockCoord);
			
			FChunkColumn* Column = Columns.Find(Address.Column);
			if (!Column)
			{
				return false;
			}
			
			FChunkSection& Section = Column->GetSection(Address.SectionIndex);
			
			if (Section.GetBlockType(Address.Local) == BlockType)
				return false;

			Section.SetBlockType(Address.Local, BlockType);
			return true;
		}
		
	private:
		TMap<FIntPoint, FChunkColumn> Columns;
	};
}