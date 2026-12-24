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
	
	for (int32 SectionX = -1; SectionX <= 0; ++SectionX)
	{
		const FIntVector SectionCoord(SectionX, 0, 0);
		
		const FName ComponentName(*FString::Printf(TEXT("Section_%d"), SectionX));
		UProceduralMeshComponent* Mesh = CreateDefaultSubobject<UProceduralMeshComponent>(ComponentName);
		
		Mesh->SetupAttachment(GetRootComponent());
		
		const FIntVector SectionOriginBlockCoord = SectionCoord * Voxel::SectionSizeInBlocks;
		const FVector SectionRelativePosition = FVector(SectionOriginBlockCoord) * Voxel::BlockSizeInCm;
		Mesh->SetRelativeLocation(SectionRelativePosition);
		
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		
		SectionMeshes.Add(SectionCoord, Mesh);
	}
}

void AVoxelSectionPreview::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	ResetPreviewWorld();
}

void AVoxelSectionPreview::DebugSetBlock(FIntVector WorldBlockCoord, bool bStone)
{
	/* Try to change the block */
	const Voxel::FBlockAddress Address = Voxel::ResolveBlockAddress(WorldBlockCoord);
	const FIntVector SectionCoord = Address.GetSectionCoord();
	
	if (!SectionMeshes.Contains(SectionCoord))
		return;
	
	const Voxel::EBlockType BlockType = bStone ? Voxel::EBlockType::Stone : Voxel::EBlockType::Air;
	
	if (!PreviewWorld.TrySetBlockType(WorldBlockCoord, BlockType))
		return;
	
	/* If block changed, rebuild the influenced sections */
	RebuildSection(SectionCoord);
	
	for (int32 Axis = 0; Axis < 3; ++Axis)
	{
		const int32 LocalAxisCoord = Address.LocalBlockCoord[Axis];
		
		if (LocalAxisCoord != 0 && LocalAxisCoord != Voxel::SectionSizeInBlocks - 1)
			continue;
		
		FIntVector NeighbourSectionCoord = SectionCoord;
		NeighbourSectionCoord[Axis] += LocalAxisCoord == 0 ? -1 : 1;
		
		if (SectionMeshes.Contains(NeighbourSectionCoord))
			RebuildSection(NeighbourSectionCoord);
	}
}

void AVoxelSectionPreview::BeginPlay()
{
	Super::BeginPlay();
	
	ResetPreviewWorld();
}

void AVoxelSectionPreview::ResetPreviewWorld()
{
	PreviewWorld = Voxel::FVoxelWorld();
	
	PreviewWorld.EnsureColumn(FIntPoint(-1, 0));
	PreviewWorld.EnsureColumn(FIntPoint(0, 0));

	// Generate test blocks.
	for (int32 Y = 0; Y < 3; ++Y)
	{
		for (int32 X = -2; X < 2; ++X)
		{
			const int32 HeightInBlocks = X < 0 ? 1 : 2;

			for (int32 Z = 0; Z < HeightInBlocks; ++Z)
			{
				const FIntVector WorldBlockCoord(X, Y, Z);
				PreviewWorld.TrySetBlockType(WorldBlockCoord, Voxel::EBlockType::Stone);
			}
		}
	}
	
	for (const auto& Pair : SectionMeshes)
	{
		RebuildSection(Pair.Key);
	}
}

void AVoxelSectionPreview::RebuildSection(const FIntVector& SectionCoord)
{
	UProceduralMeshComponent* Mesh = SectionMeshes[SectionCoord];
		
	const Voxel::FChunkSection& Section = *PreviewWorld.FindSection(SectionCoord);

	const FIntVector SectionOriginBlockCoord = SectionCoord * Voxel::SectionSizeInBlocks;
	const auto SampleOutside = [this, SectionOriginBlockCoord](FIntVector LocalBlockCoord)
	{
		const FIntVector WorldBlockCoord = SectionOriginBlockCoord + LocalBlockCoord;
		return PreviewWorld.GetBlockType(WorldBlockCoord);
	};
		
	const Voxel::FChunkMeshData MeshData = bUseGreedy 
		? Voxel::FChunkMesher::BuildGreedyMesh(Section, SampleOutside)
		: Voxel::FChunkMesher::BuildCulledMesh(Section, SampleOutside);
		
	if (MeshData.Indices.IsEmpty())
	{
		Mesh->ClearMeshSection(0);
	}
	else
	{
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
	}
	
	
	UE_LOG(
		LogVoxelCraft,
		Log,
		TEXT("Section=%s Mesher=%s Vertices=%d, Triangles=%d Quads=%d"),
		*SectionCoord.ToString(),
		bUseGreedy ? TEXT("Greedy") : TEXT("Culled"),
		MeshData.Vertices.Num(),
		MeshData.Indices.Num() / 3,
		MeshData.Indices.Num() / 6
	);
}


