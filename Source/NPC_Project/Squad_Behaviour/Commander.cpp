// Fill out your copyright notice in the Description page of Project Settings.


#include "Squad_Behaviour/Commander.h"

// Sets default values
ACommander::ACommander()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ACommander::BeginPlay()
{
	Super::BeginPlay();
	Resources = 2;

	GetWorldTimerManager().SetTimer(CountdownTimerHandle, this, &ACommander::AdvanceTimer, 1.0f, true);
}

// Called every frame
void ACommander::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ACommander::AdvanceTimer()
{
	--CountdownTime;
	if (CountdownTime < 1)
	{
		CountdownHasFinished();
	}
}

void ACommander::CountdownHasFinished()
{
	FVector Location(1642.000000, 180.000000, 369.000000);
	FRotator Rotation(0.0f, 0.0f, 0.0f);
	FVector Scale(1.0f, 1.0f, 1.0f);
	FActorSpawnParameters SpawnInfo;
	SpawnInfo.bDeferConstruction = false;
	SpawnInfo.Owner = this;
	SpawnInfo.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	FTransform SpawnTransform = FTransform(Rotation, Location);

	// class ANPC_Unit* TempUnit = GetWorld()->SpawnActor<class ANPC_Unit>(Unit1, Location, Rotation, SpawnInfo);

	class ANPC_Unit* TempUnit = GetWorld()->SpawnActorDeferred<class ANPC_Unit>(Unit1, SpawnTransform);

	class ASquad* TempSquad = GetWorld()->SpawnActorDeferred<class ASquad>(ASquad::StaticClass(), SpawnTransform);

	TempUnit->SetActiveSquad(TempSquad);

	TempUnit->SetTeam(Team);
	TempSquad->SetTeam(Team);

	TempSquad->AddUnitToSquad(TempUnit);

	TempSquad->FinishSpawning(SpawnTransform);
	TempUnit->FinishSpawning(SpawnTransform, true);


	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Unit Spawned"));
	}

	--Resources;

	if (Resources > 0) {
		CountdownTime = CountdownMax;
	}
	else {
		GetWorldTimerManager().PauseTimer(CountdownTimerHandle);
	}
}

void ACommander::AddResources() {
	Resources++;
	if (GetWorldTimerManager().IsTimerPaused(CountdownTimerHandle)) {
		CountdownTime = CountdownMax;
		GetWorldTimerManager().UnPauseTimer(CountdownTimerHandle);
	}
}