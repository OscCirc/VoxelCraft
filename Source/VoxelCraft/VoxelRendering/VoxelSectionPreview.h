// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VoxelSectionPreview.generated.h"

class UProceduralMeshComponent;

UCLASS()
class VOXELCRAFT_API AVoxelSectionPreview : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AVoxelSectionPreview();

	virtual void OnConstruction(const FTransform& Transform) override;
private:
	UPROPERTY(VisibleAnywhere, Category = "Voxel")
	TMap<FIntVector, TObjectPtr<UProceduralMeshComponent>> SectionMeshes;
	
	UPROPERTY(EditAnywhere, Category = "Voxel")
	bool bUseGreedy = true;
};
