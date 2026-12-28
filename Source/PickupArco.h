#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PickupArco.generated.h"

class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class SPARATUTTO_API APickupArco : public AActor
{
    GENERATED_BODY()

public:
    APickupArco();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
    USphereComponent* Sfera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
    UStaticMeshComponent* Mesh;

protected:
    virtual void BeginPlay() override;

    UFUNCTION()
    void AlOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);
};