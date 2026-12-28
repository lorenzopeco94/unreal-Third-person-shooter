#include "MunizioniComponent.h"
#include "TimerManager.h"
#include "Engine/World.h"

UMunizioniComponent::UMunizioniComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UMunizioniComponent::BeginPlay()
{
    Super::BeginPlay();
    Munizioni = MunizioniMax;
}

bool UMunizioniComponent::PuoSparare() const
{
    return Munizioni > 0 && !bInRicarica;
}

bool UMunizioniComponent::PuoRicaricare() const
{
    return !bInRicarica && Munizioni < MunizioniMax;
}

bool UMunizioniComponent::ConsumaColpo()
{
    if (!PuoSparare())
    {
        return false;
    }

    --Munizioni;
    return true;
}

bool UMunizioniComponent::IniziaRicarica(float Durata)
{
    if (bInRicarica || Munizioni >= MunizioniMax)
    {
        return false;
    }

    bInRicarica = true;
    GetWorld()->GetTimerManager().SetTimer(
        TimerRicarica, this, &UMunizioniComponent::FinisciRicarica,
        FMath::Max(Durata, 0.01f), false);
    return true;
}

void UMunizioniComponent::FinisciRicarica()
{
    Munizioni = MunizioniMax;
    bInRicarica = false;
    RicaricaFinita.Broadcast();
}