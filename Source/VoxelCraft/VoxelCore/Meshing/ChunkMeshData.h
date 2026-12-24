#pragma once

#include "CoreMinimal.h"

namespace Voxel
{
	struct FChunkMeshData
	{
		TArray<FVector> Vertices;	// Mesh-local positions in centimeters.
		TArray<int32> Indices;
		TArray<FVector> Normals;
		TArray<FVector2D> UVs;
	};
}