#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FootballPlayer.generated.h"

UCLASS()
class GRIDIRONLIVE_API AFootballPlayer : public AActor
{
    GENERATED_BODY()

    public:
        AFootballPlayer();

        UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components")
        USkeletalMeshComponent* MeshComp;

        UPROPERTY(BlueprintReadOnly, Category="Animation")
        float CurrentSpeed = 0.0f

        void UpdateSpeed(float NewSpeed);
};

