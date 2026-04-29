#include "RotatingPlatform.h"

ARotatingPlatform::ARotatingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;

	PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlatformMesh"));
	RootComponent = PlatformMesh;

	// Z축으로 1초에 90도 회전
	RotationVelocity = FRotator(0.f, 90.f, 0.f); 
}

void ARotatingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// 액터 전체를 회전시킵니다.
	AddActorLocalRotation(RotationVelocity * DeltaTime);
}