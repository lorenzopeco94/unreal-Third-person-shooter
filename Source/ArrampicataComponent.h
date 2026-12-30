#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ArrampicataComponent.generated.h"

class ACharacter;
class UCharacterMovementComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnArrampicataCambiata, bool, bInArrampicata);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class SPARATUTTO_API UArrampicataComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UArrampicataComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Arrampicata")
	bool InizioArrampicata();

	UFUNCTION(BlueprintCallable, Category = "Arrampicata")
	void FineArrampicata();

	// Su: +1 sale, -1 scende. Destra: +1 destra, -1 sinistra.
	UFUNCTION(BlueprintCallable, Category = "Arrampicata")
	void MuoviArrampicata(float Su, float Destra);

	UPROPERTY(BlueprintReadOnly, Category = "Arrampicata")
	bool bInArrampicata = false;

	// True mentre il personaggio sale sopra il bordo del muro
	UPROPERTY(BlueprintReadOnly, Category = "Arrampicata")
	bool bScavalcando = false;

	// Per l'Animation Blueprint
	UPROPERTY(BlueprintReadOnly, Category = "Arrampicata")
	float InputSu = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Arrampicata")
	float InputDestra = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Arrampicata")
	float DistanzaRilevamento = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Arrampicata")
	float VelocitaArrampicata = 150.f;

	// Quanto sotto la testa cerchiamo il piano sopra il bordo
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Arrampicata")
	float AltezzaMassimaBordo = 150.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Arrampicata")
	float VelocitaScavalco = 250.f;

	UPROPERTY(BlueprintAssignable, Category = "Arrampicata")
	FOnArrampicataCambiata AllaArrampicataCambiata;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	ACharacter* Personaggio = nullptr;

	UPROPERTY()
	UCharacterMovementComponent* Movimento = nullptr;

	FVector NormaleParete = FVector::ZeroVector;
	FVector DestinazioneScavalco = FVector::ZeroVector;
	float TempoUltimoInput = 0.f;

	bool CercaParete(FHitResult& Hit) const;
	bool CercaBordo(FVector& Destinazione) const;
};
