#include "MyCustomPawn.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

// Sets default values
AMyCustomPawn::AMyCustomPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	// 1. 컴포넌트 생성 및 계층 구조 설정
	CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComponent"));
	RootComponent = CapsuleComponent;
	CapsuleComponent->InitCapsuleSize(40.0f, 90.0f);

	SkeletalMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComponent"));
	SkeletalMeshComponent->SetupAttachment(RootComponent);

	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComponent"));
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->TargetArmLength = 400.0f;
	
	// 주의: Controller 회전을 사용하지 않으므로 false로 설정
	SpringArmComponent->bUsePawnControlRotation = false; 

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComponent"));
	CameraComponent->SetupAttachment(SpringArmComponent, USpringArmComponent::SocketName);
	CameraComponent->bUsePawnControlRotation = false;

	// 2. Physics 설정 (물리 대신 코드로 직접 제어)
	CapsuleComponent->SetSimulatePhysics(false);
	SkeletalMeshComponent->SetSimulatePhysics(false);

	// 기본 속도 설정
	MoveSpeed = 600.0f;
	RotationSpeed = 100.0f;
}

void AMyCustomPawn::BeginPlay()
{
	Super::BeginPlay();

	// IMC(Input Mapping Context) 매핑
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}

void AMyCustomPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMyCustomPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// 액션 바인딩
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// IA_Move 바인딩
		if (IA_Move)
		{
			EnhancedInputComponent->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AMyCustomPawn::Move);
		}

		// IA_Look 바인딩
		if (IA_Look)
		{
			EnhancedInputComponent->BindAction(IA_Look, ETriggerEvent::Triggered, this, &AMyCustomPawn::Look);
		}
	}
}

void AMyCustomPawn::Move(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();
	
	// 프레임 독립성을 위한 DeltaTime
	float DeltaTime = GetWorld()->GetDeltaSeconds();

	// Pawn의 Forward(X축), Right(Y축)을 기준으로 로컬 오프셋 계산
	FVector LocalOffset = FVector(MovementVector.Y, MovementVector.X, 0.0f) * MoveSpeed * DeltaTime;

	// AddActorLocalOffset을 활용한 이동 구현
	AddActorLocalOffset(LocalOffset, true);
}

void AMyCustomPawn::Look(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	
	// 프레임 독립성을 위한 DeltaTime
	float DeltaTime = GetWorld()->GetDeltaSeconds();

	// 마우스 입력값으로 Yaw와 Pitch를 직접 계산
	float YawRotation = LookAxisVector.X * RotationSpeed * DeltaTime;
	float PitchRotation = LookAxisVector.Y * RotationSpeed * DeltaTime * -1.0f; // Y축 반전 적용
	
	// 좌우 회전(Yaw): Pawn 자체를 회전시킴
	AddActorLocalRotation(FRotator(0.0f, YawRotation, 0.0f));

	// 상하 회전(Pitch): 전체 Pawn을 기울이면 캡슐이 눕혀지므로, 카메라가 달려있는 SpringArm만 회전시킴
	SpringArmComponent->AddLocalRotation(FRotator(PitchRotation, 0.0f, 0.0f));
}