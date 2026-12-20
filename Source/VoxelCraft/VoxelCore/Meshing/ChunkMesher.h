#pragma once

#include "CoreMinimal.h"
#include "VoxelCore/BlockTypes.h"
#include "VoxelCore/Meshing/ChunkMeshData.h"

namespace Voxel
{
	class FChunkSection;
	using FBoundarySampler = TFunctionRef<EBlockType(FIntVector)>;
	
	struct FBlockFace
	{
		FIntVector Direction;
		FIntVector Corners[4];
		
		FIntVector GetAxisU() const { return Corners[3] - Corners[0]; }
		FIntVector GetAxisV() const { return Corners[1] - Corners[0]; }
		
		// Get the index of origin block of the slice
		FIntVector GetSliceOrigin(const int32 Slice) const { return Corners[0] * (SectionSize - 1) - Direction * Slice; }
	};
	using FFaceMask = EBlockType[SectionSize][SectionSize];
	
	class FChunkMesher
	{
	public:
		static FChunkMeshData BuildNaiveMesh(const FChunkSection& ChunkSection);
		static FChunkMeshData BuildCulledMesh(const FChunkSection& ChunkSection);
		static FChunkMeshData BuildCulledMesh(const FChunkSection& ChunkSection, const FBoundarySampler& SampleOutside);
		static FChunkMeshData BuildGreedyMesh(const FChunkSection& ChunkSection);
		static FChunkMeshData BuildGreedyMesh(const FChunkSection& ChunkSection, const FBoundarySampler& SamplerOutside);
		
	private:
		static void AppendQuad(
			FChunkMeshData& MeshData,
			const FVector& V0,
			const FVector& V1,
			const FVector& V2,
			const FVector& V3,
			const FVector& Normal,
			const FIntPoint& Size = FIntPoint(1, 1)
		);
		static FChunkMeshData BuildMesh(const FChunkSection& ChunkSection, bool bCullHiddenFace, const FBoundarySampler& SampleOutside);
		
		// Utils
		static bool IsOccluded(const FIntVector Neighbour, const FChunkSection& Section, const FBoundarySampler& Sampler);
		static void BuildFaceMask(const FChunkSection& Section, FFaceMask& Mask, const FBlockFace& Face, int32 Slice, const FBoundarySampler& Sampler);
		static FIntPoint ConsumeRectangle(FFaceMask& Mask, int32 U, int32 V);
	};
}