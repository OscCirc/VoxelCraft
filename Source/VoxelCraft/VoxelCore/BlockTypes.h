#pragma once

#include "CoreTypes.h"

namespace Voxel
{
	using FBlockID = uint16;
	
	enum class EBlockType : FBlockID
	{
		Air = 0,
		Stone = 1
	};
	
	inline constexpr int32 SectionSizeInBlocks = 16;
	inline constexpr int32 WorldHeightInBlocks = 128;
	inline constexpr double BlockSizeInCm = 100.0;
}
