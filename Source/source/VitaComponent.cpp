#include "VitaComponent.h"

UVitaComponent::UVitaComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UVitaComponent::BeginPlay()
{
    Super::BeginPlay();
    Vita = VitaMax;
}

void UVitaComponent::PrendiDanno(float Danno)
{
    if (Vita <= 0.f)
    {
        return;
    }

    Vita = FMath::Clamp(Vita - Danno, 0.f, VitaMax);
    AlDanno.Broadcast(Danno, GetPercentualeVita());
    if (Vita <= 0.f)
    {
        AllaMorte.Broadcast();
    }
}

float UVitaComponent::GetPercentualeVita() const
{
    return VitaMax > 0.f ? Vita / VitaMax : 0.f;
}