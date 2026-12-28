#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ArmaComponent.generated.h"

UENUM(BlueprintType)
enum class EArma : uint8
{
    Fucile UMETA(DisplayName = "Fucile"),
    Arco   UMETA(DisplayName = "Arco")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnArmaCambiata, EArma, NuovaArma);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SPARATUTTO_API UArmaComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UArmaComponent();

    UPROPERTY(BlueprintReadOnly, Category = "Arma")
    EArma ArmaAttuale = EArma::Fucile;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Arma")
    bool bArcoSbloccato = false;

    UPROPERTY(BlueprintAssignable, Category = "Arma")
    FOnArmaCambiata AllaCambioArma;

    UFUNCTION(BlueprintCallable, Category = "Arma")
    void SbloccaArco();

    UFUNCTION(BlueprintCallable, Category = "Arma")
    bool CambiaArma();
};