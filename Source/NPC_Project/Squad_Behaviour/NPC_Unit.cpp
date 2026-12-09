// Fill out your copyright notice in the Description page of Project Settings.


#include "Squad_Behaviour/NPC_Unit.h"
#include "Squad_Behaviour/Squad.h"

// Sets default values
ANPC_Unit::ANPC_Unit()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ANPC_Unit::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ANPC_Unit::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ANPC_Unit::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

ASquad* ANPC_Unit::GetActiveSquad() {
	return ActiveSquad;
}

void ANPC_Unit::SetActiveSquad(ASquad* _Squad) {
	if (ActiveSquad != nullptr) {
		ActiveSquad->RemoveUnitFromSquad(this);
	}
	ActiveSquad = _Squad;
	ActiveSquad->AddUnitToSquad(this);
}

int32 ANPC_Unit::GetTeam() {
	return Team;
}

void ANPC_Unit::SetTeam(int32 teamNum) {
	Team = teamNum;
}

void ANPC_Unit::CreateOwnSquad() {
	// ActiveSquad = something idk
}