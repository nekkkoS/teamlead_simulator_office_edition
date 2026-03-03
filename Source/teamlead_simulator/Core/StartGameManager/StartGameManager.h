// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "teamlead_simulator/Core/ResettableSubsystem/ResettableSubsystem.h"
#include "StartGameManager.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTeammatesDataUpdated);
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UStartGameManager : public UGameInstanceSubsystem, public IResettableSubsystem
{
	GENERATED_BODY()

public:
	FOnTeammatesDataUpdated OnTeammatesDataUpdated;

protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

private:
	void ShowStartWidgetInHUD() const;

	void ClearChatHistory() const;
	
	// Реплей подсистемы
	virtual void ResetToInitialState_Implementation() override;
};
