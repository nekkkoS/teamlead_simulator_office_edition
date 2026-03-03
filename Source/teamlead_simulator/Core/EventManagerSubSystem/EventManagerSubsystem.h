// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "EventManagerSubsystem.generated.h"

class UTeamLeadSubsystem;
class UTimeManager;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UEventManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	void SetTrueAttendDaylyk() { DidAttendDaylyk = true; }
	void SetTrueAttendOneOnOne() { DidAttendOneOnOne = true; }
	void SetTrueAttendTeamLeadSync() { DidAttendTeamLeadSync = true; }
	void SetTrueAttendInterview() { DidAttendInterview = true; }

protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

private:

	UPROPERTY()
	UTimeManager* TimeManager;

	UPROPERTY()
	UTeamLeadSubsystem* LeadStatsManager;

	UFUNCTION()
	void OnTimeChanged();

	void ChangeTeamLeadStats();

	bool DidAttendDaylyk = false;
	bool DidAttendOneOnOne = false;
	bool DidAttendTeamLeadSync = false;
	bool DidAttendInterview = false;
};
