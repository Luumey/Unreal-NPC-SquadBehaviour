// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Squad_Behaviour/NPC_Unit.h"
#include "Squad_Behaviour/Squad.h"
#include "GameFramework/Actor.h"
#include "Commander.generated.h"

UCLASS( ClassGroup = (Custom), meta = (BlueprintSpawnableComponent), Blueprintable )
class NPC_PROJECT_API ACommander : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACommander();

	UPROPERTY(EditAnywhere)
	int32 Team;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UnitTypes")
	TSubclassOf<class ANPC_Unit> Unit1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UnitTypes")
	TSubclassOf<class ANPC_Unit> Unit2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UnitTypes")
	TSubclassOf<class ANPC_Unit> Unit3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UnitTypes")
	TSubclassOf<class ANPC_Unit> Unit4;

	int32 Resources;

	int32 CountdownTime;

	// How long does it take to produce units, in seconds
	UPROPERTY(EditAnywhere)
	int32 CountdownMax;

	void CountdownHasFinished();

	void AdvanceTimer();

	FTimerHandle CountdownTimerHandle;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void AddResources();

};
