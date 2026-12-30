#include "ArrampicataComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"

UArrampicataComponent::UArrampicataComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UArrampicataComponent::BeginPlay()
{
	Super::BeginPlay();

	Personaggio = Cast<ACharacter>(GetOwner());
	if (Personaggio)
	{
		Movimento = Personaggio->GetCharacterMovement();
	}
}

bool UArrampicataComponent::CercaParete(FHitResult& Hit) const
{
	if (!Personaggio)
	{
		return false;
	}

	const FVector Inizio = Personaggio->GetActorLocation();
	const FVector Fine = Inizio + Personaggio->GetActorForwardVector() * DistanzaRilevamento;

	FCollisionQueryParams Parametri;
	Parametri.AddIgnoredActor(Personaggio);

	return GetWorld()->LineTraceSingleByChannel(Hit, Inizio, Fine, ECC_Visibility, Parametri);
}

// Cerca il piano sopra il muro: un raggio dall'alto verso il basso davanti al personaggio
bool UArrampicataComponent::CercaBordo(FVector& Destinazione) const
{
	if (!Personaggio)
	{
		return false;
	}

	const float MezzaAltezza = Personaggio->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const FVector Posizione = Personaggio->GetActorLocation();
	const FVector Avanti = Personaggio->GetActorForwardVector();

	const FVector Inizio = Posizione + Avanti * DistanzaRilevamento + FVector::UpVector * 50.f;
	const FVector Fine = Inizio - FVector::UpVector * (MezzaAltezza + AltezzaMassimaBordo);

	FCollisionQueryParams Parametri;
	Parametri.AddIgnoredActor(Personaggio);

	FHitResult Hit;
	// Solo superfici orizzontali dove si può stare in piedi
	if (GetWorld()->LineTraceSingleByChannel(Hit, Inizio, Fine, ECC_Visibility, Parametri)
		&& Hit.ImpactNormal.Z > 0.7f)
	{
		Destinazione = FVector(Hit.ImpactPoint.X, Hit.ImpactPoint.Y, Hit.ImpactPoint.Z + MezzaAltezza + 2.f);
		return true;
	}

	return false;
}

bool UArrampicataComponent::InizioArrampicata()
{
	if (bInArrampicata || !Personaggio || !Movimento)
	{
		return false;
	}

	FHitResult Hit;
	// Solo pareti verticali: la normale deve essere quasi orizzontale
	if (!CercaParete(Hit) || FMath::Abs(Hit.ImpactNormal.Z) > 0.3f)
	{
		return false;
	}

	NormaleParete = Hit.ImpactNormal;
	bInArrampicata = true;
	bScavalcando = false;

	Movimento->StopMovementImmediately();
	Movimento->SetMovementMode(MOVE_Flying);
	Movimento->bOrientRotationToMovement = false;
	Movimento->MaxFlySpeed = VelocitaArrampicata;
	Movimento->BrakingDecelerationFlying = 2000.f;

	// Il personaggio guarda la parete
	const FRotator Verso(0.f, (-NormaleParete).Rotation().Yaw, 0.f);
	Personaggio->SetActorRotation(Verso);

	AllaArrampicataCambiata.Broadcast(true);
	return true;
}

void UArrampicataComponent::FineArrampicata()
{
	if (!bInArrampicata || !Movimento)
	{
		return;
	}

	bInArrampicata = false;
	bScavalcando = false;
	InputSu = 0.f;
	InputDestra = 0.f;

	Movimento->SetMovementMode(MOVE_Falling);
	Movimento->bOrientRotationToMovement = true;

	AllaArrampicataCambiata.Broadcast(false);
}

void UArrampicataComponent::MuoviArrampicata(float Su, float Destra)
{
	if (!bInArrampicata || bScavalcando || !Personaggio)
	{
		return;
	}

	InputSu = Su;
	InputDestra = Destra;
	TempoUltimoInput = GetWorld()->GetTimeSeconds();

	Personaggio->AddMovementInput(FVector::UpVector, Su);
	Personaggio->AddMovementInput(Personaggio->GetActorRightVector(), Destra);
}

void UArrampicataComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bInArrampicata || !Personaggio)
	{
		return;
	}

	// Scavalco del bordo: prima in verticale, poi in avanti sopra il muro
	if (bScavalcando)
	{
		const FVector Posizione = Personaggio->GetActorLocation();
		FVector Bersaglio = DestinazioneScavalco;
		if (Posizione.Z < DestinazioneScavalco.Z - 5.f)
		{
			Bersaglio = FVector(Posizione.X, Posizione.Y, DestinazioneScavalco.Z);
		}

		const FVector Nuova = FMath::VInterpConstantTo(Posizione, Bersaglio, DeltaTime, VelocitaScavalco);
		Personaggio->SetActorLocation(Nuova);

		if (Nuova.Equals(DestinazioneScavalco, 5.f))
		{
			FineArrampicata();
		}
		return;
	}

	// Se non premi più niente, l'input si azzera
	if (GetWorld()->GetTimeSeconds() - TempoUltimoInput > 0.1f)
	{
		InputSu = 0.f;
		InputDestra = 0.f;
	}

	FHitResult Hit;
	if (!CercaParete(Hit))
	{
		// La parete è finita: se stavi salendo, cerca il piano sopra e scavalca
		FVector Destinazione;
		if (InputSu > 0.f && CercaBordo(Destinazione))
		{
			DestinazioneScavalco = Destinazione;
			bScavalcando = true;
			Movimento->StopMovementImmediately();
			return;
		}

		FineArrampicata();
		return;
	}

	// Segue la parete anche se è leggermente inclinata
	NormaleParete = Hit.ImpactNormal;
	const FRotator Verso(0.f, (-NormaleParete).Rotation().Yaw, 0.f);
	Personaggio->SetActorRotation(Verso);
}