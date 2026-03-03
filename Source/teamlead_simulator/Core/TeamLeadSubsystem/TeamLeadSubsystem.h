// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "teamlead_simulator/Core/ResettableSubsystem/ResettableSubsystem.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "TeamLeadSubsystem.generated.h"

class UTimeManager;
class UTeammate;
class UTask;
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStatsChanged);

/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTeamLeadSubsystem : public UGameInstanceSubsystem, public IResettableSubsystem
{
	GENERATED_BODY()

protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	

	//------------ Работа с задачами ------------

public:
	void WorkOnTask();
	
	bool ReviewTask(UTask* Task);

	void SendToQATeammateTaskWithoutLooking(UTask* Task) const;

	void ReturnToDeveloper(UTask* Task);

	void TakeTask(UTask* Task);
	
	void WriteTests() const;
	
	void WriteQAInstructions() const;

	bool IsAvailable() const { return CurrentTask == nullptr; }

	const UTask* GetCurrentTask() const { return CurrentTask; }

	void SendToQACurrentTask();
	

	//------------ Статы лида ------------

public:
	void ModifyHealth(float Delta);

	void ModifyBurnout(float Delta);

	void ModifyCompanyStatus(float Delta);

	void ModifyProductivity(float Delta);

	float GetHealthAsNumber() const { return Health; }

	float GetBurnoutAsNumber() const { return Burnout; }

	float GetCompanyStatusAsNumber() const { return CompanyStatus; }

	float GetProductivityAsNumber() const { return Productivity; }

	FText GetHealthStatus() const;
	
	FText GetBurnoutStatus() const;
	
	FText GetCompanyStatus() const;
	
	FText GetProductivityStatus() const;

	UPROPERTY(BlueprintAssignable)
	FOnStatsChanged OnStatsChanged;

	UPROPERTY(EditDefaultsOnly)
	UTexture2D* Avatar = LoadObject<UTexture2D>(nullptr, TEXT("/Game/UI/Images/ChatPartnerMockAvaImage.ChatPartnerMockAvaImage"));

protected:
	UPROPERTY(meta = (ClampMin = 0, ClampMax = 100))
	float Health = 100.0f;

	UPROPERTY(meta = (ClampMin = 0, ClampMax = 100))
	float Burnout = 0.0f;

	UPROPERTY(meta = (ClampMin = 0, ClampMax = 100))
	float CompanyStatus = 100.0f;

	UPROPERTY(meta = (ClampMin = 0, ClampMax = 200))
	float Productivity = 100.0f;

	
	//------------ Работает лид или отдыхает ------------

public:
	void SetAmIWorking(const bool AmIWorkingIn) { AmIWorking = AmIWorkingIn; }
	void SetDoWorkOnWeekend(const bool DoWorkOnWeekendIn) { DoWorkOnWeekend = DoWorkOnWeekendIn; }

private:
	void ClampStats();

	UPROPERTY()
	UTask* CurrentTask = nullptr;

	UPROPERTY()
	TArray<UTask*> TaskArray;

	UPROPERTY()
	UTimeManager* TimeManager;

	// Флаг работает тимлид сейчас или отдыхает
	bool AmIWorking = true;

	// Флаг работает тимллид на выходных или отдыхает (по сути нужен только в функции CheckStartWorkDay)
	bool DoWorkOnWeekend = false;

	UFUNCTION()
	void OnTimeChanged();

	void CheckStartWorkDay();

	// Реплей подсистемы
	virtual void ResetToInitialState_Implementation() override;
};
