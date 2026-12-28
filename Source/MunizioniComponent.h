#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MunizioniComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRicaricaFinita);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SPARATUTTO_API UMunizioniComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UMunizioniComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Munizioni")
    int32 MunizioniMax = 30;

    UPROPERTY(BlueprintReadOnly, Category = "Munizioni")
    int32 Munizioni = 30;

    UPROPERTY(BlueprintReadOnly, Category = "Munizioni")
    bool bInRicarica = false;

    UPROPERTY(BlueprintAssignable, Category = "Munizioni")
    FOnRicaricaFinita RicaricaFinita;

    UFUNCTION(BlueprintPure, Category = "Munizioni")
    bool PuoSparare() const;
    UFUNCTION(BlueprintPure, Category = "Munizioni")
    bool PuoRicaricare() const;
    UFUNCTION(BlueprintCallable, Category = "Munizioni")
    bool ConsumaColpo();

    UFUNCTION(BlueprintCallable, Category = "Munizioni")
    bool IniziaRicarica(float Durata);

protected:
    virtual void BeginPlay() override;

private:
    FTimerHandle TimerRicarica;

    void FinisciRicarica();
};