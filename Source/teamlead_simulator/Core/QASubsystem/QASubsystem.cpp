// Fill out your copyright notice in the Description page of Project Settings.


#include "QASubsystem.h"

#include "teamlead_simulator/Core/GameReplaySubsystem/GameReplaySubsystem.h"
#include "teamlead_simulator/Core/ProductionSubsystem/ProductionSubsystem.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"

void UQASubsystem::SubmitTaskForTesting(UTask* Task)
{
	Task->SetStatus(ETaskStatus::InTesting);
	TasksOnTesting.Add(Task);
	OnSubmitTaskForTesting.Broadcast();
}

void UQASubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UGameReplaySubsystem::StaticClass());
	Collection.InitializeDependency(UTimeManager::StaticClass());
	Super::Initialize(Collection);

	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);

	TimeManager->OnTimeChanged.AddDynamic(this, &UQASubsystem::OnTimeChanged);

	ProductionSubsystem = GetGameInstance()->GetSubsystem<UProductionSubsystem>();
	check(ProductionSubsystem);
}

void UQASubsystem::OnTimeChanged()
{
	if (!TimeManager->IsWeekend() && TimeManager->IsWorkTime())
	{
		TArray<UTask*> TasksCopy = TasksOnTesting;
		for (UTask* Task : TasksCopy)
		{
			check(Task->GetStatus() == ETaskStatus::InTesting);
			ProcessTestingForTask(Task);
		}
	}
}

void UQASubsystem::ProcessTestingForTask(UTask* Task)
{
	if (!Task)
		return;
	
	Task->DecrementRemainingTestingHours();
	if (Task->GetRemainingTestingHours() > 0)
		return;  // Ещё тестируем
	
	// Время на тестирование истекло
	
	const int32 Bugs = Task->GetUndiscoveredBugsCount();
	const int32 BugsFound = FMath::FloorToInt(FMath::FRand() * Bugs * 0.5f);
	Task->ReduceUndiscoveredBugsCount(BugsFound);
	if (BugsFound > 3)  // Сомнительно, но думаю автор в TS коде пытался это сделать ради баланса
	{
		// Возвращаем таску разработчику
		Task->SetFoundBugsCount(BugsFound);
		Task->SetRemainingHours(Task->GetFoundBugsCount() + 1);
		Task->SetIsReturnedFromTesting();

		if (Task->GetIsTeamLeadResponsible())
		{
			UTeamLeadSubsystem* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
			if (!TeamLead)
				return;

			TeamLead->TakeTask(Task);
		}
		else
		{
			UTeammate* ResponsibleProgrammer = Task->GetResponsibleProgrammer();
			check(ResponsibleProgrammer);
			ResponsibleProgrammer->TakeTask(Task);
			Task->SetStatus(ETaskStatus::InDevelopment);
		}

		TasksOnTesting.Remove(Task);
		return;
	}

	ProductionSubsystem->SendTaskToProduction(Task);
	TasksOnTesting.Remove(Task);
}

void UQASubsystem::ResetToInitialState_Implementation()
{
	TasksOnTesting.Empty();
}
