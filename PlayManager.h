#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IWebSocket.h"
#include "PlayManager.generated.h"

USTRUCT()
struct FEntityTarget
{
    GENERATED_BODY()

    FVector TargetLocation = FVector::ZeroVector;
    FRotator TargetRotation = FRotator::ZeroRotator;
    FString Side;
};

UCLASS()
class GRIDIRONLIVE_API APlayManager : public AActor
{
    GENERATED_BODY()

    public:
        APlayManager();

    protected:
        virtual void BeginPlay() override;
        virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    public:
        virtual void Tick(float DeltaTime) override;

        UPROPERTY(EditAnywhere, Category = "Streaming")
        FString ServerURL = TEXT("ws://localhost:8765");

        UPROPERTY(EditAnywhere, Category = "Entities")
        TSubclassOf<AActor> OffenseActorClass;

        UPROPERTY(EditAnywhere, Category = "Entities")
        TSubclassOf<AActor> DefenseActorClass;

        UPROPERTY(EditAnywhere, Category = "Entities")
        TSubclassOf<AActor> BallActorClass;

        UPROPERTY(EditAnywhere, Category = "Interpolation")
        float InterpSpeed = 12.0f;
    
    private:
        TSharedPtr<IWebSocket> WebSocket;

        UPROPERTY()
        TMap<FString, AActor*> SpawnedEntities;

        TMap<FString, FEntityTarget> TargetStates;

        void OnMessageRecieved(const FString& Message);
};