#include "FootballPlayer.h"
#include "Components/SkeletalMeshComponent.h"

AFootballPlayer::AFootballPlayer()
{
    PrimaryActorTick.bCanEverTick = false;

    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    MeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("PlayerMesh"));

    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
}


void AFootballPlayer::UpdateSpeed(float NewSpeed)
{
    CurrentSpeed = NewSpeed;
}