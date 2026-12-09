// Fill out your copyright notice in the Description page of Project Settings.


#include "Squad_Behaviour/Squad.h"

// Sets default values for this component's properties
ASquad::ASquad()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryActorTick.bCanEverTick = true;

	MergeZone = CreateDefaultSubobject<USphereComponent>(FName("SphereComponent"));
	MergeZone->SetSphereRadius(1000.0f);
	MergeZone->OnComponentBeginOverlap.AddDynamic(this, &ASquad::OnOverlapBegin);
	MergeZone->OnComponentEndOverlap.AddDynamic(this, &ASquad::OnOverlapEnd);

	EmptyQuat = FQuat(0.0);
	TickCounter = 0;

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, GetActorLabel() + TEXT(" Created"));
	}
}


// Called when the game starts
void ASquad::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void ASquad::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (TickCounter >= 5) {
		CalculateSquadAveragePosition();
		// MoveComponent(const FVector& Delta, const FQuat& NewRotation, bool bSweep, FHitResult* Hit, EMoveComponentFlags MoveFlags, ETeleportType Teleport)
		SetActorLocation(SquadAveragePosition);
		// MergeZone->MoveComponent(SquadAveragePosition, EmptyQuat, true);
		TickCounter = -1;
	}
	
	TickCounter++;
}


void ASquad::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) {

	ANPC_Unit* NPC_Unit = Cast<ANPC_Unit>(OtherActor);

	if (NPC_Unit)
	{
		if (NPC_Unit->GetActiveSquad() == this) {
			return;
		}

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, GetActorLabel() + TEXT(" Overlapped with ") + OtherActor->GetActorLabel() + TEXT(" which belongs to team ") + FString::FromInt(NPC_Unit->GetTeam()));
		}

		if (NPC_Unit->GetTeam() != Team) {

			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, GetActorLabel() + TEXT(" overlapped with enemy team member"));
			}
		}
		else {

			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, GetActorLabel() + TEXT(" overlapped with team member"));
			}
			if (ShouldSquadsMerge()) {
				TArray<ANPC_Unit*>* TempSquad = NPC_Unit->GetActiveSquad()->GetSquadMembers();
				for (int i = 0; i < TempSquad->Num(); i++) {
					Squad_Members.AddUnique((*TempSquad)[i]);
				}
				NPC_Unit->GetActiveSquad()->RemoveAllUnits();

				for (int i = 0; i < Squad_Members.Num(); i++) {
					Squad_Members[i]->SetActiveSquad(this);
				}

				if (GEngine)
				{
					GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, TEXT("Two squads merged into one") + FString::FromInt(NPC_Unit->GetTeam()) + FString::FromInt(NPC_Unit->GetTeam()) );
				}
				if (GEngine)
				{
					GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, Squad_Members[0]->GetActorLabel() + TEXT(" and ") + Squad_Members[0]->GetActorLabel() + TEXT(" merged"));
				}
			}

		}
	}
	else {
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, GetActorLabel() + TEXT(" overlapped with ") + OtherActor->GetActorLabel());
		}
	}

}

void ASquad::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) {
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, GetActorLabel() + TEXT(" overlap end"));
	}
}

void ASquad::CalculateSquadAveragePosition() {
	float AverageX = 0;
	float AverageY = 0;
	float AverageZ = 0;

	for (int i = 0; i < Squad_Members.Num(); i++) {
		AverageX += Squad_Members[i]->GetActorLocation().X;
		AverageY += Squad_Members[i]->GetActorLocation().Y;
		AverageZ += Squad_Members[i]->GetActorLocation().Z;
	}

	AverageX /= Squad_Members.Num();
	AverageY /= Squad_Members.Num();
	AverageZ /= Squad_Members.Num();

	SquadAveragePosition = FVector(AverageX, AverageY, AverageZ);
}

void ASquad::AddUnitToSquad(ANPC_Unit* _Unit) {
	Squad_Members.Add(_Unit);
}

void ASquad::RemoveUnitFromSquad(ANPC_Unit* _Unit) {
	Squad_Members.RemoveSingle(_Unit);
	if (Squad_Members.Num() <= 0) {
		MarkAsGarbage();
	}
}

bool ASquad::ShouldSquadsMerge() {
	return true;
}

TArray<ANPC_Unit*>* ASquad::GetSquadMembers() {
	return &Squad_Members;
}

void ASquad::RemoveAllUnits() {
	for (int i = 0; i < Squad_Members.Num(); i++) {
		RemoveUnitFromSquad(Squad_Members[i]);
	}
}

int32 ASquad::GetTeam() {
	return Team;
}

void ASquad::SetTeam(int32 teamNum) {
	Team = teamNum;
}