#pragma once

#include "VoxelCore/BlockTypes.h"
#include "VoxelCore/VoxelCoordinate.h"

namespace Voxel
{
	class FChunkSection
	{
	public:
		EBlockType GetBlockType(const FIntVector Local) const
		{
			return Blocks[ToLinearIndex(Local)];
		}
		
		void SetBlockType(const FIntVector Local, const EBlockType BlockType)
		{
			Blocks[ToLinearIndex(Local)] = BlockType;
		}
		
	private:
		EBlockType Blocks[SectionSize * SectionSize * SectionSize]{};
	};
}