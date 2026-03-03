// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "teamlead_simulator/Core/ResettableSubsystem/ResettableSubsystem.h"
#include "TaskManager.generated.h"

enum class EProgrammerSkillName : uint8;
enum class ETaskStatus : uint8;
class UTask;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTaskManager : public UGameInstanceSubsystem, public IResettableSubsystem
{
	GENERATED_BODY()

protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

public:
	void CreateTask(const FString& Name, const int32 EstimatedHours,
		const TArray<EProgrammerSkillName>& InRequiredSkills);
	TArray<UTask*> GetTasksByStatus(ETaskStatus Status) const;
	const TArray<UTask*>& GetAllTasks() const { return TaskArray; }

private:
	void CreateTasks();
	
	UPROPERTY()
	TArray<UTask*> TaskArray;

	void ShuffleTasks();

	// Реплей подсистемы
	virtual void ResetToInitialState_Implementation() override;
};
