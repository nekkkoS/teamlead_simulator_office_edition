// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "teamlead_simulator/Core/ResettableSubsystem/ResettableSubsystem.h"
#include "QASubsystem.generated.h"

class UProductionSubsystem;
class UTimeManager;
class UTask;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSubmitTaskForTesting);
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UQASubsystem : public UGameInstanceSubsystem, public IResettableSubsystem
{
	GENERATED_BODY()

public:
	void SubmitTaskForTesting(UTask* Task);

	FOnSubmitTaskForTesting OnSubmitTaskForTesting;

protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

private:
	UPROPERTY()
	TArray<UTask*> TasksOnTesting;

	UPROPERTY()
	UTimeManager* TimeManager;

	UFUNCTION()
	void OnTimeChanged();

	void ProcessTestingForTask(UTask* Task);

	UPROPERTY()
	UProductionSubsystem* ProductionSubsystem;

	// Реплей подсистемы
	virtual void ResetToInitialState_Implementation() override;
};
