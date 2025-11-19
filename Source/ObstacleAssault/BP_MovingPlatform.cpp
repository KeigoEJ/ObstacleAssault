// Fill out your copyright notice in the Description page of Project Settings.


#include "BP_MovingPlatform.h"

// Sets default values
ABP_MovingPlatform::ABP_MovingPlatform()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

int MyTestFuction(float myFloatParam, int myIntParameter, FString myStringParam)
{
	UE_LOG(LogTemp, Display, TEXT("My Float parameter is: %f %d"), myFloatParam, myIntParameter);
	UE_LOG(LogTemp, Display, TEXT("My String Parameter is: %s"), *myStringParam);

	return 17;
}

// Called when the game starts or when spawned
void ABP_MovingPlatform::BeginPlay()
{
	Super::BeginPlay();

	FString myName = GetName();
	int returnValue = MyTestFuction(3.5f, 20, myName);
	UE_LOG(LogTemp, Display, TEXT("The return value is: %d"), returnValue);

	startLocation = GetActorLocation();

}

// Called every frame
void ABP_MovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	MovePlatform(DeltaTime);
	RotatePlatform(DeltaTime);
	RotateMe(DeltaTime);
}

void ABP_MovingPlatform::MovePlatform(float DeltaTime)
{
	FVector currentLocation = GetActorLocation();
	currentLocation = currentLocation + (platformVelocity * DeltaTime);


	SetActorLocation(currentLocation);

	distanceMoved = GetDistanceMoved(startLocation, currentLocation);

	if (distanceMoved >= moveDistance)
	{
		float overshoot = distanceMoved - moveDistance;
		FString platformName = GetName();

		UE_LOG(LogTemp, Display, TEXT("%s OVERSHOOT: %f"), *platformName,overshoot);

		FVector moveDirection = platformVelocity.GetSafeNormal();
		FVector newStartLocation = startLocation + moveDirection * moveDistance;
		SetActorLocation(newStartLocation);
		startLocation = newStartLocation;

		platformVelocity = -platformVelocity;
	}
}

void ABP_MovingPlatform::RotatePlatform(float DeltaTime)
{
	FRotator currentRotation = GetActorRotation();
	currentRotation = currentRotation + (platformRotation * DeltaTime);

	SetActorRotation(currentRotation);
}

void ABP_MovingPlatform::RotateMe(float DeltaTime)
{
	return;
}

float ABP_MovingPlatform::GetDistanceMoved(FVector currentPlace, FVector startPlace)
{
	float distanceMovedBy = FVector::Dist(startPlace, currentPlace);

	return distanceMovedBy;
}
