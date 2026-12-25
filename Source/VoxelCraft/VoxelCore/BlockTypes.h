#pragma once

#include "CoreTypes.h"

namespace Voxel
{
	using FBlockID = uint16;
	
	enum class EBlockType : FBlockID
	{
		Air   = 0,
		Stone = 1,
		Dirt  = 2,
		Grass = 3
	};

	enum class EBlockTexture : uint8
	{
		Empty	  = 0,
		Stone     = 1,
		Dirt      = 2,
		GrassTop  = 3,
		GrassSide = 4
	};
	
	enum class EBlockRenderLayer : uint8
	{
		None		= 0,
		Opaque		= 1,
		Cutout		= 2,
		Translucent = 3
	};
	
	inline constexpr int32 SectionSizeInBlocks = 16;
	inline constexpr int32 WorldHeightInBlocks = 128;
	inline constexpr double BlockSizeInCm = 100.0;
}
