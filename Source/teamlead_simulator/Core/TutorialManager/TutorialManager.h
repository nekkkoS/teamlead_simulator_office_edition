// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "teamlead_simulator/Core/ResettableSubsystem/ResettableSubsystem.h"
#include "TutorialManager.generated.h"

class UTimeManager;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTutorialManager : public UGameInstanceSubsystem, public IResettableSubsystem
{
	GENERATED_BODY()
	
public:
	void SetShouldShowTutorial(const bool ShouldShowTutorialIn) { ShouldShowTutorial = ShouldShowTutorialIn; }

protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

private:
	UPROPERTY()
	UTimeManager* TimeManager;

	UFUNCTION()
	void OnTimeChanged();
	
	bool ShouldShowTutorial = true;

	// Реплей подсистемы
	virtual void ResetToInitialState_Implementation() override;
};
