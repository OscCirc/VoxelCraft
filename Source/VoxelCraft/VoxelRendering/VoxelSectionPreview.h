// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VoxelCore/VoxelWorld.h"
#include "VoxelSectionPreview.generated.h"

class UProceduralMeshComponent;
class UMaterialInterface;

UCLASS()
class VOXELCRAFT_API AVoxelSectionPreview : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AVoxelSectionPreview();

	virtual void OnConstruction(const FTransform& Transform) override;
	
	UFUNCTION()
	void DebugSetBlock(FIntVector WorldBlockCoord, bool bStone);
	
protected:
	virtual void BeginPlay() override;
	
private:
	UPROPERTY(VisibleAnywhere, Category = "Voxel")
	TMap<FIntVector, TObjectPtr<UProceduralMeshComponent>> SectionMeshes;
	
	Voxel::FVoxelWorld PreviewWorld;
	
	UPROPERTY(EditAnywhere, Category = "Voxel")
	bool bUseGreedy = true;

	UPROPERTY(EditAnywhere, Category = "Voxel|Rendering")
	TObjectPtr<UMaterialInterface> OpaqueMaterials;
	
	UPROPERTY(EditAnywhere, Category = "Voxel|Rendering")
	TObjectPtr<UMaterialInterface> CutoutMaterials;
	
	UPROPERTY(EditAnywhere, Category = "Voxel|Rendering")
	TObjectPtr<UMaterialInterface> TranslucentMaterials;
	void ResetPreviewWorld();
	
	void RebuildSection(const FIntVector& SectionCoord);
};
