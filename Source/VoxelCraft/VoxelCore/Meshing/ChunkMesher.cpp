#include "VoxelCore/Meshing/ChunkMesher.h"

#include "CoreMinimal.h"
#include "VoxelCore/VoxelCoordinate.h"
#include "VoxelCore/ChunkSection.h"
#include "VoxelCore/BlockRegistry.h"

#include "VoxelCore/BlockTypes.h"

namespace Voxel
{
	const FBlockFace BlockFaces[] =
	{
		// +X
		{
			{1, 0, 0},
			{{1,1,1}, {1,1,0}, {1,0,0}, {1,0,1}}
		},
		// -X
		{
	        {-1, 0, 0},
			{{0,0,1}, {0,0,0}, {0,1,0}, {0,1,1}}
		},
		// +Y
		{
	        {0, 1, 0},
			{{0,1,1}, {0,1,0}, {1,1,0}, {1,1,1}}
		},
		// -Y
		{
	        {0, -1, 0},
			{{1,0,1}, {1,0,0}, {0,0,0}, {0,0,1}}
		},
		// +Z
		{
	        {0, 0, 1},
			{{0,1,1}, {1,1,1}, {1,0,1}, {0,0,1}}
		},
		// -Z
		{
	        {0, 0, -1},
			{{0,0,0}, {1,0,0}, {1,1,0}, {0,1,0}}
		}
	};
	
	void FChunkMesher::AppendQuad(FChunkMeshData& MeshData, const FVector& V0, const FVector& V1, const FVector& V2,
		const FVector& V3, const FVector& Normal, const EBlockTexture BlockTexture, const FIntPoint& QuadSizeInBlocks)
	{
		const int32 BaseIndex = MeshData.Vertices.Num();
    	
		MeshData.Vertices.Append({V0, V1, V2, V3});
    	
		MeshData.Indices.Append({
			BaseIndex, BaseIndex + 1, BaseIndex + 3,
			BaseIndex + 1, BaseIndex + 2, BaseIndex + 3
		});
    	
		MeshData.Normals.Append({Normal, Normal, Normal, Normal});
    	
		MeshData.UVs.Append({
			FVector2D{0, 0},
			FVector2D{0, double(QuadSizeInBlocks.Y)},
			FVector2D{double(QuadSizeInBlocks.X), double(QuadSizeInBlocks.Y)},
			FVector2D{double(QuadSizeInBlocks.X), 0}
		});
		
		const FVector2D TextureLayerUV = FVector2D(static_cast<double>(BlockTexture), 0);
		MeshData.TextureLayerUVs.Append({
			TextureLayerUV,
			TextureLayerUV,
			TextureLayerUV,
			TextureLayerUV
		});
	}

	FChunkMeshResult FChunkMesher::BuildNaiveMesh(const FChunkSection& ChunkSection)
	{
		return BuildMesh(ChunkSection, false,
			[](FIntVector) { return EBlockType::Air; }
		);
	}

	FChunkMeshResult FChunkMesher::BuildCulledMesh(const FChunkSection& ChunkSection)
	{
		return BuildMesh(ChunkSection, true,
			[](FIntVector) { return EBlockType::Air; }
		);
	}

	FChunkMeshResult FChunkMesher::BuildCulledMesh(const FChunkSection& ChunkSection, const FBoundarySampler& SampleOutside)
	{
		return BuildMesh(ChunkSection, true, SampleOutside);
	}

	FChunkMeshResult FChunkMesher::BuildGreedyMesh(const FChunkSection& ChunkSection)
	{
		return BuildGreedyMesh(ChunkSection,
			[](FIntVector) { return EBlockType::Air; }
		);
	}

	FChunkMeshResult FChunkMesher::BuildGreedyMesh(const FChunkSection& ChunkSection,
		const FBoundarySampler& SampleOutside)
	{
		FChunkMeshResult ChunkMeshResult;
		
		FFaceMask Mask;
		for (const FBlockFace& Face : BlockFaces)
		{
			const FIntVector AxisU = Face.GetAxisU();
			const FIntVector AxisV = Face.GetAxisV();
			for (int32 SliceIndex = 0; SliceIndex < SectionSizeInBlocks; ++SliceIndex)
			{
				BuildFaceMask(ChunkSection, Mask, Face, SliceIndex, SampleOutside);
				
				const FIntVector SliceOriginBlockCoord = Face.GetSliceOriginBlockCoord(SliceIndex);
				
				for (int32 V = 0; V < SectionSizeInBlocks; ++V)
				{
					for (int32 U = 0; U < SectionSizeInBlocks; ++U)
					{
						const EBlockType BlockType = Mask[V][U];
						
						if (BlockType == EBlockType::Air)
							continue;
						
						const FBlockDefinition BlockDefinition = GetBlockDefinition(BlockType);
						FChunkMeshData* ChunkMeshData = ChunkMeshResult.FindLayer(BlockDefinition.RenderLayer);
						
						const FIntPoint QuadSizeInBlocks = ConsumeRectangle(Mask, U, V);
						
						const FIntVector LocalBlockCoord = SliceOriginBlockCoord + AxisU * U + AxisV * V;
						const FIntVector LocalVertexCoord = LocalBlockCoord + Face.CornerOffsets[0];

						const FIntVector DU = AxisU * QuadSizeInBlocks.X;
						const FIntVector DV = AxisV * QuadSizeInBlocks.Y;
						
						AppendQuad(*ChunkMeshData,
							FVector(LocalVertexCoord) * BlockSizeInCm,
							FVector(LocalVertexCoord + DV) * BlockSizeInCm,
							FVector(LocalVertexCoord + DU + DV) * BlockSizeInCm,
							FVector(LocalVertexCoord + DU) * BlockSizeInCm,
							FVector(Face.Direction),
							BlockDefinition.GetBlockTexture(Face.Direction.Z),
							QuadSizeInBlocks
						);
					}
				}
			}
		}
		
		return ChunkMeshResult;
	}

	FChunkMeshResult FChunkMesher::BuildMesh(const FChunkSection& ChunkSection, bool bCullHiddenFace, const FBoundarySampler& SampleOutside)
	{
		FChunkMeshResult ChunkMeshResult;
		
		for (int32 Z = 0; Z < SectionSizeInBlocks; ++Z)
		{
			for (int32 Y = 0; Y < SectionSizeInBlocks; ++Y)
			{
				for (int32 X = 0; X < SectionSizeInBlocks; ++X)
				{
					const FIntVector LocalBlockCoord(X, Y, Z);
					const EBlockType BlockType = ChunkSection.GetBlockType(LocalBlockCoord);
					const FBlockDefinition& BlockDefinition = GetBlockDefinition(BlockType);
					if (BlockDefinition.RenderLayer == EBlockRenderLayer::None)
						continue;
					
					FChunkMeshData* ChunkMeshData = ChunkMeshResult.FindLayer(BlockDefinition.RenderLayer);
					for (const FBlockFace& Face : BlockFaces)
					{
						if (bCullHiddenFace && IsOccluded(LocalBlockCoord + Face.Direction, ChunkSection, SampleOutside))
							continue;
						
						AppendQuad(
							*ChunkMeshData,
							FVector(LocalBlockCoord + Face.CornerOffsets[0]) * BlockSizeInCm,
							FVector(LocalBlockCoord + Face.CornerOffsets[1]) * BlockSizeInCm,
							FVector(LocalBlockCoord + Face.CornerOffsets[2]) * BlockSizeInCm,
							FVector(LocalBlockCoord + Face.CornerOffsets[3]) * BlockSizeInCm,
							FVector(Face.Direction),
							BlockDefinition.GetBlockTexture(Face.Direction.Z)
							);
					}
					
				}
			}
		}
		
		return ChunkMeshResult;
	}

	bool FChunkMesher::IsOccluded(const FIntVector NeighborLocalBlockCoord, const FChunkSection& Section,
		const FBoundarySampler& SampleOutside)
	{
		return IsInsideSection(NeighborLocalBlockCoord)
			? GetBlockDefinition(Section.GetBlockType(NeighborLocalBlockCoord)).bOccludeNeighborFace
			: GetBlockDefinition(SampleOutside(NeighborLocalBlockCoord)).bOccludeNeighborFace;
	}

	/* 
	 * Build face mask per slice.
	 * For each quad, we check if the block is renderable and if its neighbor does not occlude the block.
	 * If so, we set the block type in the mask as its original type.
	 * If not, we set it as Air instead.
	 */
	void FChunkMesher::BuildFaceMask(const FChunkSection& Section, FFaceMask& Mask, const FBlockFace& Face,
		const int32 SliceIndex, const FBoundarySampler& SampleOutside)
	{
		const FIntVector SliceOriginBlockCoord = Face.GetSliceOriginBlockCoord(SliceIndex);
		
		const FIntVector AxisU = Face.GetAxisU();
		const FIntVector AxisV = Face.GetAxisV();
		
		for (int32 V = 0; V < SectionSizeInBlocks; ++V)
		{
			for (int32 U = 0; U < SectionSizeInBlocks; ++U)
			{
				const FIntVector LocalBlockCoord = SliceOriginBlockCoord + AxisU * U + AxisV * V;
				
				const EBlockType BlockType = Section.GetBlockType(LocalBlockCoord);
				
				Mask[V][U] = EBlockType::Air;
				
				// The block itself should be renderable, and it should not be occluded by its neighbor
				if (GetBlockDefinition(BlockType).RenderLayer != EBlockRenderLayer::None
					&& !IsOccluded(LocalBlockCoord + Face.Direction, Section, SampleOutside))
				{
					Mask[V][U] = BlockType;
				}
			}
		}
	}

	// Greedily expand a same-type rectangle from the origin
	FIntPoint FChunkMesher::ConsumeRectangle(FFaceMask& Mask, int32 U, int32 V)
	{
		const EBlockType Type = Mask[V][U];
		
		// Horizontal expansion
		int32 Width = 1;
		while (U + Width < SectionSizeInBlocks && Mask[V][U + Width] == Type)
		{
			Width++;
		}
		
		// Vertical expansion
		int32 Height = 1;
		while (V + Height < SectionSizeInBlocks)
		{
			int32 Offset = 0;
			
			while (Offset < Width && Mask[V + Height][U + Offset] == Type)
			{
				++Offset;
			}
			
			if (Offset < Width)
				break;
			
			++Height;
		}

		// Cleanup quad in the mask
		for (int32 OffsetV = 0; OffsetV < Height; ++OffsetV)
		{
			for (int32 OffsetU = 0; OffsetU < Width; ++OffsetU)
			{
				Mask[V + OffsetV][U + OffsetU] = EBlockType::Air;
			}
		}
		
		return FIntPoint(Width, Height);
	}
}


