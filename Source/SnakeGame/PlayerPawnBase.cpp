#include "PlayerPawnBase.h"
#include "Components/InputComponent.h"

APlayerPawnBase::APlayerPawnBase()
{
    PrimaryActorTick.bCanEverTick = true;

    PawnCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("PawnCamera"));
    RootComponent = PawnCamera;
}

void APlayerPawnBase::BeginPlay()
{
    Super::BeginPlay();
    SetActorRotation(FRotator(-90.0f, 0.0f, 0.0f));
    CreateSnakeActor();
}

void APlayerPawnBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (IsValid(SnakeActor) && SnakeActor->SnakeElements.Num() > 0)
    {
        if (ASnakeElementBase* Head = SnakeActor->SnakeElements[0])
        {
            if (IsValid(Head))
            {
                FVector HeadLoc = Head->GetActorLocation();
                FVector Offset(0.0f, 0.0f, 1500.0f);
                PawnCamera->SetWorldLocation(HeadLoc + Offset);
            }
        }
    }
}

void APlayerPawnBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis("Vertical", this, &APlayerPawnBase::HandlePlayerVerticalInput);
    PlayerInputComponent->BindAxis("Horizontal", this, &APlayerPawnBase::HandlePlayerHorizontalInput);
}

void APlayerPawnBase::CreateSnakeActor()
{
    if (SnakeActorClass)
    {
        SnakeActor = GetWorld()->SpawnActor<ASnakeBase>(SnakeActorClass, FTransform());
    }
}

void APlayerPawnBase::HandlePlayerVerticalInput(float Value)
{
    if (!IsValid(SnakeActor)) return;

    if (Value > 0.1f)      SnakeActor->SetMoveDirection(EMovementDirection::UP);
    else if (Value < -0.1f) SnakeActor->SetMoveDirection(EMovementDirection::DOWN);
}

void APlayerPawnBase::HandlePlayerHorizontalInput(float Value)
{
    if (!IsValid(SnakeActor)) return;

    if (Value > 0.1f)      SnakeActor->SetMoveDirection(EMovementDirection::RIGHT);
    else if (Value < -0.1f) SnakeActor->SetMoveDirection(EMovementDirection::LEFT);
}