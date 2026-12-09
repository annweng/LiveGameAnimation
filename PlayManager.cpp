#include "PlayManager.h"
#include "WebSocketModule.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

APlayManager::APlayManager()
{
    PrimaryActorTick.bCanEverTick = true;
}

void APlayManager::BeginPlay()
{
    Super::BeginPlay();

    if(!FModuleManager::Get().IsModuleLoaded("WebSockets"))
    {
        FModuleManager::LoadModuleChecked<FWebSocketsModule>("WebSockets");
    }

    WebSocket = FWebSocketsModule::Get().CreateWebSocket(ServerURL);

    WebSocket->OnConnected().AddLambda([]()
    {
        UE_LOG(LogTemp, Log, TEXT("Connected to Python replay server!"));
    });

    WebSocket->OnConnectionError().AddLambda([](const FString& Error)
    {
        UE_LOG(LogTemp, Log, TEXT("WebSocket Error: %s"), *Error);
    });

    WebSocket->OnMessage().AddUObject(this, &APlayManager::OnMessageRecieved);
    WebSocket->Connect();

}

void APlayManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (WebSocket.isValid() && WebSocket->IsConnected())
    {
        WebSocket->Close();
    }
    Super::EndPlay(EndPlayReason);
}

void APlayManager::OnMessageRecieved(const FString& Message)
{
    TSharedPtr<FJsonObject> JsonObject;
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Message);

    if (!FJsonSerializer::Deserialize(Reader, JsonObject) || !JsonObject.IsValid())
    {
        return;
    }

    const TArray<TSharedPtr<FJsonValue>>* EntitiesArray;
    if (!JsonObject->TryGetArrayField(TEXT("entities"), EntitiesArray))
    {
        return;
    }

    for (const TSharedPtr<FJsonValue>& Val : *EntitiesArray)
    {
        TSharedPtr<FJsonObject> Obj = Val->AsObject();
        if (!Obj.IsValid()) continue;

        FString Id = Obj->GetStringField(TEXT("id"));
        FString Side = Obj->GetStringField(TEXT("side"));
        double X = Obj->GetNumberField(TEXT("x"));
        double Y = -Obj->GetNumberField(TEXT("y"));
        double Z = Obj->GetNumberField(Text("z"));
        double Orientation = Obj->GetNumberField(TEXT("o"));

        float GroundOffset = (Side == TEXT("Ball")) ? 0.0f : 90.0f;
        FVector NewLoc(X,Y,Z + GroundOffset);
        FRotator NewRot(0.0f, Orientation, 0.0f);

        if (!SpawnedEntities.Contains(Id))
        {
            TSubclassOf<AActor> ClassToSpawn = OffenseActorClass;
            if (Side == TEXT("Defense")) ClassToSpawn = DefenseActorClass;
            else if (Side == TEXT("Ball")) ClassToSpawn = BallActorClass;

            if (ClassToSpawn)
            {
                AActor* NewActor = GetWorld()->SpawnActor<AActor>(ClassToSpawn, NewLoc, NewRot);
                if (NewActor)
                {
                    SpawnedEntities.Add(Id, NewActor);
                }
            }
        }

        FEntityTarget& Target = TargetStates.FindOrAdd(Id);
        Target.TargetLocation = NewLoc;
        Target.TargetRotation = NewRot;
        Target.Side = Side;
    }
}

void APlayManager::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    for (auto& Elem : SpawnedEntities)
    {
        const FString& Id = Elem.Key;
        AActor* Actor = Elem.Value;

        if (Actor && TargetStates.Contains(Id))
        {
            const FEntityTarget& Target = TargetStates[Id];
            FVector CurrentLoc = Actor->GetActorLocation();
            FRotator CurrentRot = Actor->GetActorRotation();

            Actor->SetActorLocation(FMath::VInterpTo(CurrentLoc, Target.TargetLocation, DeltaTime, InterpSpeed));
            Actor->SetActorRotation(FMath::RInterpTo(CurrentRot, Target.TargetRotation, DeltaTime, InterpSpeed));
        }
    }
}