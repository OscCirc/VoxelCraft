#pragma once

#include "CoreMinimal.h"
#include "VoxelCore/BlockTypes.h"
#include "VoxelCore/Meshing/ChunkMeshData.h"

namespace Voxel
{
	class FChunkSection;
	// The sampled block is one cell outside the section, relative to its origin.
	using FBoundarySampler = TFunctionRef<EBlockType(FIntVector LocalBlockCoord)>;
	
	struct FBlockFace
	{
		FIntVector Direction;
		FIntVector CornerOffsets[4];
		
		FIntVector GetAxisU() const { return CornerOffsets[3] - CornerOffsets[0]; }
		FIntVector GetAxisV() const { return CornerOffsets[1] - CornerOffsets[0]; }
		
		// Section-local block at (U, V) = (0, 0) on this slice.
		FIntVector GetSliceOriginBlockCoord(const int32 SliceIndex) const
		{
			return CornerOffsets[0] * (SectionSizeInBlocks - 1) - Direction * SliceIndex;
		}
	};
	using FFaceMask = EBlockType[SectionSizeInBlocks][SectionSizeInBlocks];
	
	class FChunkMesher
	{
	public:
		static FChunkMeshResult BuildNaiveMesh(const FChunkSection& ChunkSection);
		static FChunkMeshResult BuildCulledMesh(const FChunkSection& ChunkSection);
		static FChunkMeshResult BuildCulledMesh(const FChunkSection& ChunkSection, const FBoundarySampler& SampleOutside);
		static FChunkMeshResult BuildGreedyMesh(const FChunkSection& ChunkSection);
		static FChunkMeshResult BuildGreedyMesh(const FChunkSection& ChunkSection, const FBoundarySampler& SampleOutside);
		
	private:
		static void AppendQuad(
			FChunkMeshData& MeshData,
			const FVector& V0,
			const FVector& V1,
			const FVector& V2,
			const FVector& V3,
			const FVector& Normal,
			const EBlockTexture BlockTexture,
			const FIntPoint& QuadSizeInBlocks = FIntPoint(1, 1)
		);
		static FChunkMeshResult BuildMesh(const FChunkSection& ChunkSection, bool bCullHiddenFace, const FBoundarySampler& SampleOutside);
		
		// Utils
		static bool IsOccluded(FIntVector NeighborLocalBlockCoord, const FChunkSection& Section,
			const FBoundarySampler& SampleOutside);
		static void BuildFaceMask(const FChunkSection& Section, FFaceMask& Mask, const FBlockFace& Face,
			int32 SliceIndex, const FBoundarySampler& SampleOutside);
		static FIntPoint ConsumeRectangle(FFaceMask& Mask, int32 U, int32 V);
	};
}
