#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "SnakeElementBase.h"
#include "SnakeBase.generated.h"

UENUM(BlueprintType)
enum class EMovementDirection : uint8
{
    UP    UMETA(DisplayName = "Up"),
    DOWN  UMETA(DisplayName = "Down"),
    LEFT  UMETA(DisplayName = "Left"),
    RIGHT UMETA(DisplayName = "Right")
};

UCLASS()
class SNAKEGAME_API ASnakeBase : public APawn
{
    GENERATED_BODY()

public:
    ASnakeBase();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // Класс элемента змейки (Static Mesh + логика)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Snake")
    TSubclassOf<class ASnakeElementBase> SnakeElementClass;

    // Массив всех сегментов (индекс 0 — голова)
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Snake")
    TArray<class ASnakeElementBase*> SnakeElements;

    // Размер одного сегмента (расстояние между центрами)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Snake", meta = (ClampMin = "50.0", ClampMax = "500.0"))
    float ElementSize = 100.0f;

    // Время между шагами змейки (меньше = быстрее)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Snake", meta = (ClampMin = "0.1", ClampMax = "2.0"))
    float MovementSpeed = 0.5f;

    // Текущее направление движения
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Snake")
    EMovementDirection LastMoveDirection = EMovementDirection::DOWN;

    // Буфер для следующего направления (чтобы поворот применился на следующем шаге)
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Snake")
    EMovementDirection PendingDirection = EMovementDirection::DOWN;

    // Разрешение менять направление в текущем шаге
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Snake")
    bool bCanChangeDirection = true;

    UFUNCTION(BlueprintCallable, Category = "Snake")
    void AddSnakeElement(int32 ElementsNum = 1);

    UFUNCTION(BlueprintCallable, Category = "Snake")
    void SetMoveDirection(EMovementDirection NewDirection);

    UFUNCTION()
    void SnakeElementOverlap(class ASnakeElementBase* OverlappedElement, class AActor* OtherActor);

private:
    void PerformMove();
};