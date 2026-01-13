#include "SnakeElementBase.h"
#include "Components/StaticMeshComponent.h"
#include "SnakeBase.h"

ASnakeElementBase::ASnakeElementBase()
{
    PrimaryActorTick.bCanEverTick = true;

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    RootComponent = MeshComponent;

    MeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    MeshComponent->SetCollisionResponseToAllChannels(ECR_Overlap);
    MeshComponent->SetGenerateOverlapEvents(true);
}

void ASnakeElementBase::BeginPlay()
{
    Super::BeginPlay();
}

void ASnakeElementBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ASnakeElementBase::SetFirstElementType_Implementation()
{
    if (MeshComponent)
    {
        MeshComponent->OnComponentBeginOverlap.AddDynamic(this, &ASnakeElementBase::HandleBeginOverlap);
    }
}

void ASnakeElementBase::ToggleCollision()
{
    if (!MeshComponent) return;

    if (MeshComponent->GetCollisionEnabled() != ECollisionEnabled::NoCollision)
    {
        MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
    else
    {
        MeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
        MeshComponent->SetCollisionResponseToAllChannels(ECR_Overlap);
    }
}

void ASnakeElementBase::HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    
    if (!IsValid(SnakeOwner))
    {
        UE_LOG(LogTemp, Warning, TEXT("HandleBeginOverlap: SnakeOwner is NULL! Element: %s"), *GetName());
        return;
    }

    if (!IsValid(OtherActor) || OtherActor == this || OtherActor == SnakeOwner)
        return;

    
    ASnakeElementBase* OtherSnakeElem = Cast<ASnakeElementBase>(OtherActor);
    if (OtherSnakeElem && OtherSnakeElem->SnakeOwner == SnakeOwner)
    {
        
        UE_LOG(LogTemp, Warning, TEXT("Self-collision! Head hit body → Game Over"));

        
        SnakeOwner->Destroy();

        return;
    }

    
    SnakeOwner->SnakeElementOverlap(this, OtherActor);
}