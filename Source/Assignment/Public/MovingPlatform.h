#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

UCLASS()
class ASSIGNMENT_API AMovingPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	AMovingPlatform();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* PlatformMesh;

	FVector StartLocation;

	UPROPERTY(EditAnywhere, Category = "Platform Settings")
	FVector MoveDirection;

	UPROPERTY(EditAnywhere, Category = "Platform Settings")
	float MoveDistance;

	UPROPERTY(EditAnywhere, Category = "Platform Settings")
	float MoveSpeed;
};