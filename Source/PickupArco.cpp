#include "PickupArco.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "ArmaComponent.h"

APickupArco::APickupArco()
{
    PrimaryActorTick.bCanEverTick = false;

    Sfera = CreateDefaultSubobject<USphereComponent>(TEXT("Sfera"));
    Sfera->InitSphereRadius(120.f);
    Sfera->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    RootComponent = Sfera;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(RootComponent);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void APickupArco::BeginPlay()
{
    Super::BeginPlay();
    Sfera->OnComponentBeginOverlap.AddDynamic(this, &APickupArco::AlOverlap);
}

void APickupArco::AlOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor)
    {
        return;
    }

    if (UArmaComponent* Arma = OtherActor->FindComponentByClass<UArmaComponent>())
    {
        Arma->SbloccaArco();
        Destroy();
    }
}