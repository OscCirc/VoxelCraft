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
    	const FVector& V3, const FVector& Normal, const FIntPoint& Size)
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
			FVector2D{0, double(Size.Y)},
			FVector2D{double(Size.X), double(Size.Y)},
			FVector2D{double(Size.X), 0}
		});
	}

	FChunkMeshData FChunkMesher::BuildNaiveMesh(const FChunkSection& ChunkSection)
	{
		return BuildMesh(ChunkSection, false,
			[](FIntVector) { return EBlockType::Air; }
		);
	}

	FChunkMeshData FChunkMesher::BuildCulledMesh(const FChunkSection& ChunkSection)
	{
		return BuildMesh(ChunkSection, true,
			[](FIntVector) { return EBlockType::Air; }
		);
	}

	FChunkMeshData FChunkMesher::BuildCulledMesh(const FChunkSection& ChunkSection, const FBoundarySampler& SampleOutside)
	{
		return BuildMesh(ChunkSection, true, SampleOutside);
	}

	FChunkMeshData FChunkMesher::BuildGreedyMesh(const FChunkSection& ChunkSection)
	{
		return BuildGreedyMesh(ChunkSection,
			[](FIntVector) { return EBlockType::Air; }
		);
	}

	FChunkMeshData FChunkMesher::BuildGreedyMesh(const FChunkSection& ChunkSection,
		const FBoundarySampler& SamplerOutside)
	{
		FChunkMeshData ChunkMeshData;
		
		FFaceMask Mask;
		for (const FBlockFace& Face : BlockFaces)
		{
			FIntVector AxisU = Face.GetAxisU();
			FIntVector AxisV = Face.GetAxisV();
			for (int32 Slice = 0; Slice < SectionSize; ++Slice)
			{
				BuildFaceMask(ChunkSection, Mask, Face, Slice, SamplerOutside);
				
				FIntVector Origin = Face.Corners[0] * (SectionSize - 1) - Face.Direction * Slice;
				
				for (int32 V = 0; V < SectionSize; ++V)
				{
					for (int32 U = 0; U < SectionSize; ++U)
					{
						if (Mask[V][U] == EBlockType::Air)
							continue;
						
						FIntPoint Size = ConsumeRectangle(Mask, U, V);
						
						FIntVector Local = Origin + AxisU * U + AxisV * V;
						FIntVector P = Local + Face.Corners[0];

						FIntVector DU = AxisU * Size.X;
						FIntVector DV = AxisV * Size.Y;
						
						AppendQuad(ChunkMeshData,
							FVector(P) * BlockSize,
							FVector(P + DV) * BlockSize,
							FVector(P + DU + DV) * BlockSize,
							FVector(P + DU) * BlockSize,
							FVector(Face.Direction),
							Size
						);
					}
				}
			}
		}
		
		return ChunkMeshData;
	}

	FChunkMeshData FChunkMesher::BuildMesh(const FChunkSection& ChunkSection, bool bCullHiddenFace, const FBoundarySampler& SampleOutside)
	{
		FChunkMeshData ChunkMeshData;
		
		for (int32 Z = 0; Z < SectionSize; ++Z)
		{
			for (int32 Y = 0; Y < SectionSize; ++Y)
			{
				for (int32 X = 0; X < SectionSize; ++X)
				{
					const FIntVector Local(X, Y, Z);	// Block local index
					const EBlockType BlockType = ChunkSection.GetBlockType(Local);
					
					if (!GetBlockDefinition(BlockType).bRenderable)
						continue;
					
					for (const FBlockFace& Face : BlockFaces)
					{
						if (bCullHiddenFace && IsOccluded(Local + Face.Direction, ChunkSection, SampleOutside))
							continue;
						
						AppendQuad(
							ChunkMeshData,
							FVector(Local + Face.Corners[0]) * BlockSize,
							FVector(Local + Face.Corners[1]) * BlockSize,
							FVector(Local + Face.Corners[2]) * BlockSize,
							FVector(Local + Face.Corners[3]) * BlockSize,
							FVector(Face.Direction)
							);
					}
					
				}
			}
		}
		
		return ChunkMeshData;
	}

	bool FChunkMesher::IsOccluded(const FIntVector Neighbour, const FChunkSection& Section,
		const FBoundarySampler& Sampler)
	{
		return IsInsideSection(Neighbour)
			? GetBlockDefinition(Section.GetBlockType(Neighbour)).bOccludeNeighborFace 
			: GetBlockDefinition(Sampler(Neighbour)).bOccludeNeighborFace;
	}

	// Build face mask per slice
	void FChunkMesher::BuildFaceMask(const FChunkSection& Section, FFaceMask& Mask, const FBlockFace& Face, const int32 Slice, const FBoundarySampler& Sampler)
	{
		const FIntVector Origin = Face.GetSliceOrigin(Slice);
		
		const FIntVector AxisU = Face.GetAxisU();
		const FIntVector AxisV = Face.GetAxisV();
		
		for (int32 V = 0; V < SectionSize; ++V)
		{
			for (int32 U = 0; U < SectionSize; ++U)
			{
				const FIntVector Local = Origin + AxisU * U + AxisV * V;
				
				const EBlockType Type = Section.GetBlockType(Local);
				
				Mask[V][U] = EBlockType::Air;
				
				// The block itself should be renderable and it should not be occluded by its neighbour
				if (GetBlockDefinition(Type).bRenderable && !IsOccluded(Local + Face.Direction, Section, Sampler))
				{
					Mask[V][U] = Type;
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
		while (U + Width < SectionSize && Mask[V][U + Width] == Type)
		{
			Width++;
		}
		
		// Vertical expansion
		int32 Height = 1;
		while (V + Height < SectionSize)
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


