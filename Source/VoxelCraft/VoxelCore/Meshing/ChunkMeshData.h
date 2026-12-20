#pragma once

#include "CoreMinimal.h"

namespace Voxel
{
	struct FChunkMeshData
	{
		TArray<FVector> Vertices;	// Local coordinates
		TArray<int32> Indices;
		TArray<FVector> Normals;
		TArray<FVector2D> UVs;
	};
}