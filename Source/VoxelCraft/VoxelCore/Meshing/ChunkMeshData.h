#pragma once

#include "CoreMinimal.h"
#include "VoxelCore/BlockTypes.h"

namespace Voxel
{
	struct FChunkMeshData
	{
		TArray<FVector> Vertices;	// Mesh-local positions in centimeters.
		TArray<int32> Indices;
		TArray<FVector> Normals;
		
		TArray<FVector2D> UVs;				// UV0
		TArray<FVector2D> TextureLayerUVs;	// UV1
	};
	
	struct FChunkMeshResult
	{
		FChunkMeshData Opaque;
		FChunkMeshData Cutout;
		FChunkMeshData Translucent;
		
		FChunkMeshData* FindLayer(EBlockRenderLayer RenderLayer)
		{
			switch (RenderLayer)
			{
			case EBlockRenderLayer::None:
				return nullptr;
			case EBlockRenderLayer::Opaque:
				return &Opaque;
			case EBlockRenderLayer::Cutout:
				return &Cutout;
			case EBlockRenderLayer::Translucent:
				return &Translucent;
			}
			
			return nullptr;
		}
		
		int32 NumVertices() const
		{
			return Opaque.Vertices.Num()
				+ Cutout.Vertices.Num()
				+ Translucent.Vertices.Num();
		}

		int32 NumIndices() const
		{
			return Opaque.Indices.Num()
				+ Cutout.Indices.Num()
				+ Translucent.Indices.Num();
		}
	};
}
