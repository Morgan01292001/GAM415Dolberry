// Fill out your copyright notice in the Description page of Project Settings.


#include "ProcPlane.h"
#include "ProceduralMeshComponent.h"

// Sets default values
AProcPlane::AProcPlane()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	procMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("ProcMesh"));
	
	RootComponent = procMesh;
}

// Called when the game starts or when spawned
void AProcPlane::BeginPlay()
{
	Super::BeginPlay();
	
}

// This function will create a procedural mesh and probably also the mesh based on the vertices and triangles defined in the class.
void AProcPlane::PostActorCreated()
{
	Super::PostActorCreated();
	CreateMesh();
	if (PlaneMat) {
		procMesh->SetMaterial(0, PlaneMat);
	}
}

// Same here.
void AProcPlane::PostLoad()
{
	Super::PostLoad();
	CreateMesh();
	if (PlaneMat) {
		procMesh->SetMaterial(0, PlaneMat);
	}
}

// Called every frame
void AProcPlane::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// This function will create the procedural mesh based on the vertices and triangles defined in the class.
void AProcPlane::CreateMesh() {
	procMesh->CreateMeshSection(0, Vertices, Triangles, TArray<FVector>(), UV0, TArray<FColor>(), TArray<FProcMeshTangent>(), true);

}
