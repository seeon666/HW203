#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Camera/CameraComponent.h"
#include "SnakeBase.h"
#include "SnakeElementBase.h"
#include "PlayerPawnBase.generated.h"

UCLASS()
class SNAKEGAME_API APlayerPawnBase : public APawn
{
    GENERATED_BODY()

public:
    APlayerPawnBase();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    class UCameraComponent* PawnCamera;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Snake")
    TSubclassOf<class ASnakeBase> SnakeActorClass;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Snake")
    class ASnakeBase* SnakeActor;

    UFUNCTION(BlueprintCallable, Category = "Snake")
    void CreateSnakeActor();

private:
    UFUNCTION()
    void HandlePlayerVerticalInput(float Value);

    UFUNCTION()
    void HandlePlayerHorizontalInput(float Value);
};