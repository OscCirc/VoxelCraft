// Fill out your copyright notice in the Description page of Project Settings.

#include "VoxelRendering/VoxelSectionPreview.h"

#include "ProceduralMeshComponent.h"
#include "VoxelCore/ChunkSection.h"
#include "VoxelCore/Meshing/ChunkMesher.h"
#include "VoxelCraft.h"

// Sets default values
AVoxelSectionPreview::AVoxelSectionPreview()
{
	PrimaryActorTick.bCanEverTick = false;
	
	ProcMesh = CreateDefaultSubobject<UProceduralMeshComponent>("Procedural Mesh Component");
	
	SetRootComponent(ProcMesh);
	
	ProcMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AVoxelSectionPreview::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	Voxel::FChunkSection Section;
	
	// Test section
	for (int32 Y = 0; Y < 3; ++Y)
	{
		for (int32 X = 0; X < 4; ++X)
		{
			const int32 Height = X < 2 ? 1 : 2;

			for (int32 Z = 0; Z < Height; ++Z)
			{
				Section.SetBlockType(
					FIntVector(X, Y, Z),
					Voxel::EBlockType::Stone
				);
			}
		}
	}
	
	const Voxel::FChunkMeshData MeshData = bUseGreedy 
		? Voxel::FChunkMesher::BuildGreedyMesh(Section)
		: Voxel::FChunkMesher::BuildCulledMesh(Section);
	
	ProcMesh->CreateMeshSection(
		0,
		MeshData.Vertices,
		MeshData.Indices,
		MeshData.Normals,
		MeshData.UVs,
		TArray<FColor>{},
		TArray<FProcMeshTangent>{},
		false
	);
	
	UE_LOG(
		LogVoxelCraft,
		Log,
		TEXT("Mesher=%s Vertices=%d Triangles=%d Quads=%d"),
		bUseGreedy ? TEXT("Greedy") : TEXT("Culled"),
		MeshData.Vertices.Num(),
		MeshData.Indices.Num() / 3,
		MeshData.Indices.Num() / 6
	);
}


