// Fill out your copyright notice in the Description page of Project Settings.


#include "Portal.h"
#include "ShooterCharacter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
APortal::APortal()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// morgan: Portal Part 1 4:40
	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	boxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("Box Comp"));
	// Create a camera component for the paired portal view.
	sceneCapture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("Capture"));
	// morgan: Portal Part 2 9:00 trying to fix teleport offset.
	rootArrow = CreateDefaultSubobject<UArrowComponent>(TEXT("Root Arrow"));

	RootComponent = boxComp;
	mesh->SetupAttachment(boxComp);
	sceneCapture->SetupAttachment(mesh);
	rootArrow->SetupAttachment(RootComponent);

	mesh->SetCollisionResponseToAllChannels(ECR_Ignore);
}

// Called when the game starts or when spawned
void APortal::BeginPlay()
{
	Super::BeginPlay();
	
	// morgan: Portal Part 1 5:35
	boxComp->OnComponentBeginOverlap.AddDynamic(this, &APortal::OnOverlapBegin);
	mesh->SetHiddenInSceneCapture(true);

	if (mat)
	{
		mesh->SetMaterial(0, mat);
	}
}

// Called every frame
void APortal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// morgan: Portal Part 1 6:05
	UpdatePortals();
}

void APortal::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// morgan: Portal Part 1 6:30
	AShooterCharacter* playerChar = Cast<AShooterCharacter>(OtherActor);
	if (playerChar && otherPortal && !playerChar->isTeleporting)
	{
		// Teleport overlapping players to the paired portal.
		playerChar->isTeleporting = true; // probably to prevent multiple teleports in a single frame
		FVector loc = otherPortal->rootArrow->GetComponentLocation();
		playerChar->SetActorLocation(loc);

		FTimerHandle timerHandle;
		FTimerDelegate timerDelegate;
		timerDelegate.BindUFunction(this, FName("SetBool"), playerChar);
		GetWorld()->GetTimerManager().SetTimer(timerHandle, timerDelegate, 1, false);
	}
}

void APortal::SetBool(AShooterCharacter* playerChar)
{
	// morgan: Portal Part 1 9:30
	playerChar->isTeleporting = false;
}

void APortal::UpdatePortals()
{
	// morgan: Portal Part 1 10:00 probably moves the camera according to the relative player transforms from each portal.
	FVector loc = this->GetActorLocation() - otherPortal->GetActorLocation();
	FVector camLoc = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->GetTransformComponent()->GetComponentLocation();
	FRotator camRot = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0)->GetTransformComponent()->GetComponentRotation();
	FVector combinedLoc = camLoc + loc;

	// Position the capture camera relative to the paired portal.
	// This method captures things between the portal and portal's camera. I wonder how to fix this?
	sceneCapture->SetWorldLocationAndRotation(combinedLoc, camRot);
}

