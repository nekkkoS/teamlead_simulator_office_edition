// Fill out your copyright notice in the Description page of Project Settings.


#include "ProductionSubsystem.h"

#include "teamlead_simulator/Core/GameReplaySubsystem/GameReplaySubsystem.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"

void UProductionSubsystem::SendTaskToProduction(UTask* Task)
{
	if (!Task)
		return;

	// На случай, если пофиксили баг с прода, то нужно убрать таску из этого массива
	TasksWithBugsFromProductionForRepair.Remove(Task);
	
	Task->SetStatus(ETaskStatus::InProduction);
	
	if (FMath::FRand() > 0.1)
		Task->SetCanBackfireOnProduction();
	
	ProductionTasks.Add(Task);
}

void UProductionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UGameReplaySubsystem::StaticClass());
	Collection.InitializeDependency(UTimeManager::StaticClass());
	Collection.InitializeDependency(UTeamLeadSubsystem::StaticClass());

	Super::Initialize(Collection);
	
	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);
	TimeManager->OnTimeChanged.AddDynamic(this, &UProductionSubsystem::OnTimeChanged);

	TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	check(TeamLead);
}

void UProductionSubsystem::OnTimeChanged()
{
	CheckBugs();
	DecrementTimeForFixBugsOnProduction();
}

void UProductionSubsystem::CheckBugs()
{
	TArray<UTask*> Tasks = ProductionTasks;
	for (UTask* Task : Tasks)
	{
		if (!Task->GetCanBackfireOnProduction())
			return;

		const float ChanceToFindBugsOnProduction = Task->GetUndiscoveredBugsCount() * 0.15f;
		if (FMath::FRand() < ChanceToFindBugsOnProduction)
			ReturnTaskForRepair(Task);
	}
}

void UProductionSubsystem::DecrementTimeForFixBugsOnProduction()
{
	TArray<UTask*> TasksWithBugsOnProduction = TasksWithBugsFromProductionForRepair;
	for (UTask* Task : TasksWithBugsOnProduction)
	{
		if (Task->GetHoursToFixBugsOnProduction() > 0)
			Task->DecrementHoursToFixBugsOnProduction();
		
		if (Task->GetHoursToFixBugsOnProduction() == 0)
			TeamLead->ModifyCompanyStatus(-5);
	}
}

void UProductionSubsystem::ReturnTaskForRepair(UTask* Task)
{
	if (!Task)
		return;
	
	Task->SubmitForReview();
	Task->SetIsReturningFromProduction();
	TasksWithBugsFromProductionForRepair.Add(Task);
	ProductionTasks.Remove(Task);
}

void UProductionSubsystem::ResetToInitialState_Implementation()
{
	ProductionTasks.Empty();
	TasksWithBugsFromProductionForRepair.Empty();
}
