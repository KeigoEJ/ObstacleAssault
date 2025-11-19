// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BP_MovingPlatform.generated.h"

UCLASS()
class OBSTACLEASSAULT_API ABP_MovingPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABP_MovingPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void MovePlatform(float DeltaTime);
	void RotatePlatform(float DeltaTime);
	void RotateMe(float DeltaTime);
	float GetDistanceMoved(FVector startPlace, FVector currentPlace);

	UPROPERTY(EditAnywhere)
	FVector platformVelocity = FVector(0.0f,0.0f,0.0f);

	UPROPERTY(EditAnywhere)
	FRotator platformRotation = FRotator(0.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere)
	FVector testVector = FVector(1.0f, 1.0f, 1.0f);

	UPROPERTY(EditAnywhere)
	float moveDistance = 100.0f;

	UPROPERTY(VisibleAnywhere)
	float distanceMoved = 0;

	UPROPERTY(VisibleAnywhere)
	FVector startLocation;


};
