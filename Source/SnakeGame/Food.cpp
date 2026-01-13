#include "Food.h"
#include "SnakeBase.h"

AFood::AFood()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AFood::BeginPlay()
{
    Super::BeginPlay();
}

void AFood::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AFood::Interact_Implementation(AActor* Interactor, bool bIsHead)
{
    if (!bIsHead) return;

    ASnakeBase* Snake = Cast<ASnakeBase>(Interactor);
    if (IsValid(Snake))
    {
        Snake->AddSnakeElement(1);
        Destroy();
    }
}