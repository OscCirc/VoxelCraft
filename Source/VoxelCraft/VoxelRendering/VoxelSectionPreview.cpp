// Fill out your copyright notice in the Description page of Project Settings.

#include "VoxelRendering/VoxelSectionPreview.h"

#include "Components/SceneComponent.h"
#include "ProceduralMeshComponent.h"
#include "VoxelCore/ChunkSection.h"
#include "VoxelCore/Meshing/ChunkMesher.h"
#include "VoxelCore/VoxelWorld.h"
#include "VoxelCraft.h"

// Sets default values
AVoxelSectionPreview::AVoxelSectionPreview()
{
	PrimaryActorTick.bCanEverTick = false;
	
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Scene Root")));
	
	for (int32 X = -1; X <= 0; ++X)
	{
		const FIntVector Coord(X, 0, 0);
		
		const FName ComponentName(*FString::Printf(TEXT("Section_%d"), X));
		UProceduralMeshComponent* Mesh = CreateDefaultSubobject<UProceduralMeshComponent>(ComponentName);
		
		Mesh->SetupAttachment(GetRootComponent());
		
		Mesh->SetRelativeLocation(
			FVector(Coord * Voxel::SectionSize) * Voxel::BlockSize
		);
		
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		
		SectionMeshes.Add(Coord, Mesh);
	}
}

void AVoxelSectionPreview::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	Voxel::FVoxelWorld PreviewWorld;

	PreviewWorld.EnsureColumn(FIntPoint(-1, 0));
	PreviewWorld.EnsureColumn(FIntPoint(0, 0));

	// Generate test blocks.
	for (int32 Y = 0; Y < 3; ++Y)
	{
		for (int32 X = -2; X < 2; ++X)
		{
			const int32 Height = X < 0 ? 1 : 2;

			for (int32 Z = 0; Z < Height; ++Z)
			{
				PreviewWorld.TrySetBlockType(
					FIntVector(X, Y, Z),
					Voxel::EBlockType::Stone
				);
			}
		}
	}
	
	for (const auto& Pair : SectionMeshes)
	{
		FIntVector Coord = Pair.Key;
		UProceduralMeshComponent* Mesh = Pair.Value.Get();
		
		const Voxel::FChunkSection& Section = *PreviewWorld.FindSection(Coord);

		const FIntVector Origin = Coord * Voxel::SectionSize;
		const auto OutsideSampler = [&PreviewWorld, Origin](FIntVector Local)
		{
			return PreviewWorld.GetBlockType(Origin + Local);
		};
		
		const Voxel::FChunkMeshData MeshData = bUseGreedy 
			? Voxel::FChunkMesher::BuildGreedyMesh(Section, OutsideSampler)
			: Voxel::FChunkMesher::BuildCulledMesh(Section, OutsideSampler);
		
		Mesh->CreateMeshSection(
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
			TEXT("Section=%s Mesher=%s Vertices=%d, Triangles=%d Quads=%d"),
			*Coord.ToString(),
			bUseGreedy ? TEXT("Greedy") : TEXT("Culled"),
			MeshData.Vertices.Num(),
			MeshData.Indices.Num() / 3,
			MeshData.Indices.Num() / 6
		);
	}
}


