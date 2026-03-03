// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "teamlead_simulator/Core/ResettableSubsystem/ResettableSubsystem.h"
#include "EndOfGameManager.generated.h"

class UEndOfGameWidget;

UENUM(BlueprintType)
enum class EGameOverReason : uint8
{
	Win,
	Health,
	BurnOut,
	CompanyStatus,
	Deadline
};

/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UEndOfGameManager : public UGameInstanceSubsystem, public IResettableSubsystem
{
	GENERATED_BODY()

protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

private:
	UFUNCTION()
	void OnTimeChanged();

	UEndOfGameWidget* GetEndOfGameWidgetFromHUD() const;
	void BlurOnAndBlockClickOnBackGroundBtn() const;
	void BlurOffAndUnlockClickOnBackGroundBtn() const;
	void BlockShowNewDayReminder() const;
	void UnlockShowNewDayReminder() const;
	void UpdateHUDWidgetReminders() const;
	void HideAppWidgets() const;

	// Реплей подсистемы
	virtual void ResetToInitialState_Implementation() override;
};
