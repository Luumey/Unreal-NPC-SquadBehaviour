// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Squad_Behaviour/NPC_Unit.h"
#include <Components/SphereComponent.h>
#include "Squad.generated.h"

// Change this to a pawn or smth

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent), Blueprintable )
class NPC_PROJECT_API ASquad : public AActor
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	ASquad();

private:

	int TickCounter;

	FVector SquadAveragePosition;

	TArray<ANPC_Unit*> Squad_Members;

	class USphereComponent* MergeZone;

	FQuat EmptyQuat;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void CalculateSquadAveragePosition();

	bool ShouldSquadsMerge();

	int32 Team;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void SetTeam(int32 teamNum);

	int32 GetTeam();

	void AddUnitToSquad(ANPC_Unit* _Unit);

	void RemoveUnitFromSquad(ANPC_Unit* _Unit);

	TArray<ANPC_Unit*>* GetSquadMembers();

	void RemoveAllUnits();
};
