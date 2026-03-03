// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "teamlead_simulator/Core/ResettableSubsystem/ResettableSubsystem.h"
#include "TeammateManager.generated.h"

struct FTeammateInitData;
enum class EProgrammerSkillName : uint8;
enum class EProgrammerLevel : uint8;
class UTeammate;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTeammateManager : public UGameInstanceSubsystem, public IResettableSubsystem
{
	GENERATED_BODY()

protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

public:
	void CreateTeammate(const FTeammateInitData& InitData);
	
	UPROPERTY()
	TArray<UTeammate*> TeammatesArray;

private:
	void CreateTeammates();
	
	// Реплей подсистемы
	virtual void ResetToInitialState_Implementation() override;
};
