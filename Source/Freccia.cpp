#include "Freccia.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "VitaComponent.h"

AFreccia::AFreccia()
{
    PrimaryActorTick.bCanEverTick = false;

    Collisione = CreateDefaultSubobject<USphereComponent>(TEXT("Collisione"));
    Collisione->InitSphereRadius(8.f);
    Collisione->SetCollisionProfileName(TEXT("BlockAllDynamic"));
    RootComponent = Collisione;

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(RootComponent);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    Movimento = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movimento"));
    Movimento->InitialSpeed = 4000.f;
    Movimento->MaxSpeed = 4000.f;
    Movimento->ProjectileGravityScale = 0.3f;
    Movimento->bRotationFollowsVelocity = true;

    InitialLifeSpan = 5.f;
}

void AFreccia::BeginPlay()
{
    Super::BeginPlay();

    if (GetInstigator())
    {
        Collisione->IgnoreActorWhenMoving(GetInstigator(), true);
    }
    Collisione->OnComponentHit.AddDynamic(this, &AFreccia::AlColpo);
}

void AFreccia::AlColpo(UPrimitiveComponent* HitComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    if (OtherActor && OtherActor != GetInstigator())
    {
        if (UVitaComponent* Vita = OtherActor->FindComponentByClass<UVitaComponent>())
        {
            Vita->PrendiDanno(Danno);
        }
    }
    Destroy();
}