#pragma once

#include "VoxelCore/BlockTypes.h"

namespace Voxel
{
	struct FBlockDefinition
	{
		EBlockRenderLayer RenderLayer;
		bool bOccludeNeighborFace;
		
		// TODO: Maybe we can use an array to store textures, so getter can be easier.
		EBlockTexture TopTexture;
		EBlockTexture SideTexture;
		EBlockTexture BottomTexture;
		
		constexpr EBlockTexture GetBlockTexture(int32 NormalZ) const
		{
			if (NormalZ > 0)
				return TopTexture;
			if (NormalZ < 0)
				return BottomTexture;
			return SideTexture;
		}
	};
	
	inline constexpr FBlockDefinition BlockDefinitions[] =
	{
		// Air
		{
			EBlockRenderLayer::None, false,
			EBlockTexture::Empty,
			EBlockTexture::Empty,
			EBlockTexture::Empty
		},

		// Stone
		{
			EBlockRenderLayer::Opaque, true,
			EBlockTexture::Stone,
			EBlockTexture::Stone,
			EBlockTexture::Stone
		},

		// Dirt
		{
			EBlockRenderLayer::Opaque, true,
			EBlockTexture::Dirt,
			EBlockTexture::Dirt,
			EBlockTexture::Dirt
		},

		// Grass
		{
			EBlockRenderLayer::Opaque, true,
			EBlockTexture::GrassTop,
			EBlockTexture::GrassSide,
			EBlockTexture::Dirt
		}
	};
	
	inline constexpr const FBlockDefinition& GetBlockDefinition(const EBlockType BlockType)
	{
		return BlockDefinitions[static_cast<FBlockID>(BlockType)];
	}
}