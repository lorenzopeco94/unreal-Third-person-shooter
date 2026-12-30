#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VitaComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnMorteSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDannoSignature, float, Danno, float, PercentualeVita);
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SPARATUTTO_API UVitaComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UVitaComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vita")
    float VitaMax = 100.f;

    UPROPERTY(BlueprintReadOnly, Category = "Vita")
    float Vita = 100.f;

    UPROPERTY(BlueprintAssignable, Category = "Vita")
    FOnMorteSignature AllaMorte;
    UPROPERTY(BlueprintAssignable, Category = "Vita")
    FOnDannoSignature AlDanno;
    UFUNCTION(BlueprintCallable, Category = "Vita")
    void PrendiDanno(float Danno);

    UFUNCTION(BlueprintPure, Category = "Vita")
    float GetPercentualeVita() const;

protected:
    virtual void BeginPlay() override;
};