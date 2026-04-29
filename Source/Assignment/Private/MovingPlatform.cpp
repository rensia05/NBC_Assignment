#include "MovingPlatform.h"

AMovingPlatform::AMovingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;

	PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlatformMesh"));
	RootComponent = PlatformMesh;

	MoveDirection = FVector(0.f, 1.f, 0.f); // Y축(좌우) 이동
	MoveDistance = 500.f;
	MoveSpeed = 2.f;
}

void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation(); // 시작 위치 저장
}

void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 시간에 따른 사인파 생성 (-1 ~ 1 반복)
	float SineValue = FMath::Sin(GetGameTimeSinceCreation() * MoveSpeed);
	
	// 새로운 위치 계산
	FVector NewLocation = StartLocation + (MoveDirection.GetSafeNormal() * MoveDistance * SineValue);
	
	// 액터 위치 업데이트
	SetActorLocation(NewLocation);
}