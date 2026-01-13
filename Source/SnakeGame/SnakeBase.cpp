#include "SnakeBase.h"
#include "SnakeElementBase.h"
#include "Interactable.h"
#include "Engine/World.h"

ASnakeBase::ASnakeBase()
{
    PrimaryActorTick.bCanEverTick = true;
    ElementSize = 100.0f;
    MovementSpeed = 0.5f;
    LastMoveDirection = EMovementDirection::DOWN;
    PendingDirection = EMovementDirection::DOWN;  // инициализаци€ буфера
}

void ASnakeBase::BeginPlay()
{
    Super::BeginPlay();
    SetActorTickInterval(MovementSpeed);
    AddSnakeElement(5);
}

void ASnakeBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    PerformMove();
}

void ASnakeBase::AddSnakeElement(int32 ElementsNum)
{
    for (int32 i = 0; i < ElementsNum; ++i)
    {
        FVector NewLocation(SnakeElements.Num() * ElementSize, 0.0f, 0.0f);
        FTransform NewTransform(NewLocation);

        ASnakeElementBase* NewElem = GetWorld()->SpawnActor<ASnakeElementBase>(SnakeElementClass, NewTransform);
        if (!IsValid(NewElem))
        {
            UE_LOG(LogTemp, Warning, TEXT("Failed to spawn SnakeElement!"));
            continue;
        }

        NewElem->SnakeOwner = this;
        int32 Index = SnakeElements.Add(NewElem);

        if (Index == 0)
        {
            NewElem->SetFirstElementType();
        }
    }
}

void ASnakeBase::PerformMove()
{
    // ѕримен€ем отложенное направление, если оно было установлено
    if (PendingDirection != LastMoveDirection)
    {
        LastMoveDirection = PendingDirection;
    }

    bCanChangeDirection = true;  // разрешаем мен€ть направление дл€ следующего шага

    FVector MovementVector = FVector::ZeroVector;

    switch (LastMoveDirection)
    {
    case EMovementDirection::UP:    MovementVector.Y -= ElementSize; break;
    case EMovementDirection::DOWN:  MovementVector.Y += ElementSize; break;
    case EMovementDirection::LEFT:  MovementVector.X -= ElementSize; break;
    case EMovementDirection::RIGHT: MovementVector.X += ElementSize; break;
    }

    if (SnakeElements.IsValidIndex(0) && IsValid(SnakeElements[0]))
    {
        SnakeElements[0]->ToggleCollision();
    }

    for (int32 i = SnakeElements.Num() - 1; i > 0; --i)
    {
        if (SnakeElements.IsValidIndex(i) && SnakeElements.IsValidIndex(i - 1))
        {
            FVector PrevLoc = SnakeElements[i - 1]->GetActorLocation();
            SnakeElements[i]->SetActorLocation(PrevLoc);
        }
    }

    if (SnakeElements.IsValidIndex(0) && IsValid(SnakeElements[0]))
    {
        SnakeElements[0]->AddActorWorldOffset(MovementVector);
        SnakeElements[0]->ToggleCollision();
    }
}

void ASnakeBase::SnakeElementOverlap(ASnakeElementBase* OverlappedElement, AActor* OtherActor)
{
    if (!IsValid(OverlappedElement) || !IsValid(OtherActor)) return;

    int32 ElemIndex = INDEX_NONE;
    if (!SnakeElements.Find(OverlappedElement, ElemIndex)) return;

    bool bIsHead = (ElemIndex == 0);

    if (!bIsHead) return;

    ASnakeElementBase* OtherSnakeElem = Cast<ASnakeElementBase>(OtherActor);
    if (OtherSnakeElem && OtherSnakeElem->SnakeOwner == this)
    {
        UE_LOG(LogTemp, Warning, TEXT("Self-collision detected! Snake died."));
        Destroy();
        return;
    }

    if (IInteractable* InteractableInterface = Cast<IInteractable>(OtherActor))
    {
        InteractableInterface->Interact(this, bIsHead);
    }
}

void ASnakeBase::SetMoveDirection(EMovementDirection NewDirection)
{
    // «апрет 180∞ разворота
    if ((LastMoveDirection == EMovementDirection::UP && NewDirection == EMovementDirection::DOWN) ||
        (LastMoveDirection == EMovementDirection::DOWN && NewDirection == EMovementDirection::UP) ||
        (LastMoveDirection == EMovementDirection::LEFT && NewDirection == EMovementDirection::RIGHT) ||
        (LastMoveDirection == EMovementDirection::RIGHT && NewDirection == EMovementDirection::LEFT))
    {
        UE_LOG(LogTemp, Log, TEXT("180 degree turn blocked!"));
        return;
    }

    // ≈сли можно мен€ть сейчас Ч мен€ем сразу
    if (bCanChangeDirection)
    {
        LastMoveDirection = NewDirection;
        bCanChangeDirection = false;
    }
    else
    {
        // ≈сли нельз€ Ч сохран€ем дл€ следующего шага
        PendingDirection = NewDirection;
    }
}