// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include <Components/SphereComponent.h>
#include "NPC_Unit.generated.h"

UCLASS( ClassGroup = (Custom), meta = (BlueprintSpawnableComponent), Blueprintable )
class NPC_PROJECT_API ANPC_Unit : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ANPC_Unit();

private:

	bool Squadleader;

	class ASquad* ActiveSquad;

	int32 Team;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	ASquad* GetActiveSquad();

	void SetActiveSquad(ASquad* _Squad);

	int32 GetTeam();

	void SetTeam(int32 teamNum);

	void CreateOwnSquad();
};
