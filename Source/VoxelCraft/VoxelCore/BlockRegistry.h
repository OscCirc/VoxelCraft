#pragma once

#include "VoxelCore/BlockTypes.h"

namespace Voxel
{
	struct FBlockDefinition
	{
		bool bRenderable;
		bool bOccludeNeighborFace;
	};
	
	inline constexpr FBlockDefinition BlockDefinitions[] ={
		{false, false},	// Air
		{true, true}		// Stone
	};
	
	inline constexpr const FBlockDefinition& GetBlockDefinition(const EBlockType BlockType)
	{
		return BlockDefinitions[static_cast<FBlockID>(BlockType)];
	}
}