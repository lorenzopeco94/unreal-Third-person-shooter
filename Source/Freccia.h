#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Freccia.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;

UCLASS()
class SPARATUTTO_API AFreccia : public AActor
{
    GENERATED_BODY()

public:
    AFreccia();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Freccia")
    USphereComponent* Collisione;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Freccia")
    UStaticMeshComponent* Mesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Freccia")
    UProjectileMovementComponent* Movimento;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Freccia")
    float Danno = 50.f;

protected:
    virtual void BeginPlay() override;

    UFUNCTION()
    void AlColpo(UPrimitiveComponent* HitComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};