#pragma once

#include "VoxelCore/ChunkSection.h"

namespace Voxel
{
	static_assert(WorldHeightInBlocks % SectionSizeInBlocks == 0);
	inline constexpr int32 SectionsPerColumn = WorldHeightInBlocks / SectionSizeInBlocks;
	
	class FChunkColumn
	{
	public:
		FChunkSection& GetSection(const int32 SectionIndex)
		{
			return Sections[SectionIndex];
		}
		
		const FChunkSection& GetSection(const int32 SectionIndex) const
		{
			return Sections[SectionIndex];
		}
		
	private:
		FChunkSection Sections[SectionsPerColumn];
	};
	
}