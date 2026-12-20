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
	
	inline constexpr int32 SectionSize = 16;
	inline constexpr int32 WorldHeight = 128;
	inline constexpr double BlockSize = 100.0;
}
