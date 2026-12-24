#pragma once

#include "VoxelCore/BlockTypes.h"
#include "VoxelCore/VoxelCoordinate.h"

namespace Voxel
{
	class FChunkSection
	{
	public:
		EBlockType GetBlockType(const FIntVector LocalBlockCoord) const
		{
			return Blocks[ToLinearIndex(LocalBlockCoord)];
		}
		
		void SetBlockType(const FIntVector LocalBlockCoord, const EBlockType BlockType)
		{
			Blocks[ToLinearIndex(LocalBlockCoord)] = BlockType;
		}
		
	private:
		EBlockType Blocks[SectionSizeInBlocks * SectionSizeInBlocks * SectionSizeInBlocks]{};
	};
}