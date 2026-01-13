#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SnakeElementBase.generated.h"

UCLASS()
class SNAKEGAME_API ASnakeElementBase : public AActor
{
    GENERATED_BODY()

public:
    ASnakeElementBase();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    class UStaticMeshComponent* MeshComponent;

    UPROPERTY()
    class ASnakeBase* SnakeOwner;

    UFUNCTION(BlueprintNativeEvent, Category = "Snake")
    void SetFirstElementType();

    UFUNCTION(BlueprintCallable, Category = "Snake")
    void ToggleCollision();

    UFUNCTION()
    void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult);
};