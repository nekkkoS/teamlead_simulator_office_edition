// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "teamlead_simulator/Core/ResettableSubsystem/ResettableSubsystem.h"
#include "ProductionSubsystem.generated.h"

class UTeamLeadSubsystem;
class UTask;
class UTimeManager;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UProductionSubsystem : public UGameInstanceSubsystem, public IResettableSubsystem
{
	GENERATED_BODY()

public:
	void SendTaskToProduction(UTask* Task);

protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

private:
	UPROPERTY()
	UTimeManager* TimeManager;

	UPROPERTY()
	UTeamLeadSubsystem* TeamLead;

	UFUNCTION()
	void OnTimeChanged();

	UPROPERTY()
	TArray<UTask*> ProductionTasks;

	UPROPERTY()
	TArray<UTask*> TasksWithBugsFromProductionForRepair;

	void CheckBugs();
	void DecrementTimeForFixBugsOnProduction();
	void ReturnTaskForRepair(UTask* Task);

	// Реплей подсистемы
	virtual void ResetToInitialState_Implementation() override;
};
