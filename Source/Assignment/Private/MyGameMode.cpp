#include "MyGameMode.h"
#include "UObject/ConstructorHelpers.h" // ConstructorHelpers를 쓰기 위해 반드시 추가

AMyGameMode::AMyGameMode()
{
	// 1. 에디터 콘텐츠 드로어에서 BP_MyCustomPawn 우클릭 -> '레퍼런스 복사' 선택
	// 2. 복사된 경로를 TEXT("") 안에 붙여넣습니다. 
	// (주의: 경로는 /Game/... 형태여야 하며, 클래스를 불러올 땐 끝에 꼭 _C 가 붙은 형태이거나 Class'/.../' 형태여야 합니다)
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/Blueprints/Player/BP_MyCustomPawn"));
	
	if (PlayerPawnBPClass.Class != nullptr)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}