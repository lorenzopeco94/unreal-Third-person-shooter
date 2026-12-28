#include "ArmaComponent.h"

UArmaComponent::UArmaComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UArmaComponent::SbloccaArco()
{
    bArcoSbloccato = true;
}

bool UArmaComponent::CambiaArma()
{
    if (!bArcoSbloccato)
    {
        return false;
    }

    ArmaAttuale = (ArmaAttuale == EArma::Fucile) ? EArma::Arco : EArma::Fucile;
    AllaCambioArma.Broadcast(ArmaAttuale);
    return true;
}