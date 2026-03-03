// Fill out your copyright notice in the Description page of Project Settings.


#include "TeamLeadSubsystem.h"

#include "teamlead_simulator/Core/GameReplaySubsystem/GameReplaySubsystem.h"
#include "teamlead_simulator/Core/QASubsystem/QASubsystem.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"

void UTeamLeadSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UGameReplaySubsystem::StaticClass());
	Collection.InitializeDependency(UTimeManager::StaticClass());
	Super::Initialize(Collection);

	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);

	TimeManager->OnTimeChanged.AddDynamic(this, &UTeamLeadSubsystem::OnTimeChanged);
}

void UTeamLeadSubsystem::WorkOnTask()
{
	if (!CurrentTask)
	{
		if (!TaskArray.IsEmpty())
			CurrentTask = TaskArray[0];
		else
			return;
	}
	
	CurrentTask->IncrementTimeSpentHours();

	const int32 NewBugs = FMath::FloorToInt(FMath::FRand() * 2.5f);
	CurrentTask->IncreaseUndiscoveredBugsCount(NewBugs);
	
	const float WorkEffort = GetProductivityAsNumber() / 100.0f;
	CurrentTask->SetRemainingHours(FMath::Max(0, CurrentTask->GetRemainingHours() - WorkEffort));
}

bool UTeamLeadSubsystem::ReviewTask(UTask* Task)
{
	const int32 FoundBugs = FMath::RoundToInt((0.5f + FMath::FRand() * 0.5f) * Task->GetUndiscoveredBugsCount());
	Task->ReduceUndiscoveredBugsCount(FoundBugs);
	Task->SetFoundBugsCount(FoundBugs);
	return FoundBugs > 0;
}

void UTeamLeadSubsystem::SendToQATeammateTaskWithoutLooking(UTask* Task) const
{
	UQASubsystem* QA = GetGameInstance()->GetSubsystem<UQASubsystem>();
	if (QA)
		QA->SubmitTaskForTesting(Task);
}

void UTeamLeadSubsystem::ReturnToDeveloper(UTask* Task)
{
	if (!Task)
		return;

	Task->SetRemainingHours(Task->GetFoundBugsCount() + 1);

	UTeammate* ResponsibleProgrammer = Task->GetResponsibleProgrammer();
	check(ResponsibleProgrammer != nullptr);

	ResponsibleProgrammer->TakeTask(Task);
	Task->SetStatus(ETaskStatus::InDevelopment);
}

void UTeamLeadSubsystem::TakeTask(UTask* Task)
{
	if (!Task)
		return;
	
	TaskArray.Add(Task);
	CurrentTask = TaskArray[0];
	Task->AssigneeToTeamLead();
	Task->SetStatus(ETaskStatus::InDevelopment);
}

void UTeamLeadSubsystem::WriteTests() const
{
	check(CurrentTask)
	
	const float RandomFactor = 0.5f + (FMath::FRand() * 0.5f);
	const int32 BugsFound = FMath::RoundToInt(RandomFactor * CurrentTask->GetUndiscoveredBugsCount());
	CurrentTask->ReduceUndiscoveredBugsCount(BugsFound);
	CurrentTask->SetIsTestsWritten();
}

void UTeamLeadSubsystem::WriteQAInstructions() const
{
	check(CurrentTask)
	CurrentTask->WriteTestForTask();
}

void UTeamLeadSubsystem::SendToQACurrentTask()
{
	UQASubsystem* QA = GetGameInstance()->GetSubsystem<UQASubsystem>();
	if (QA)
		QA->SubmitTaskForTesting(CurrentTask);

	CurrentTask = nullptr;
	TaskArray.RemoveAt(0);

	if (!TaskArray.IsEmpty())
		CurrentTask = TaskArray[0];
}

void UTeamLeadSubsystem::ModifyHealth(float Delta)
{
	Health += Delta;
	ClampStats();
	OnStatsChanged.Broadcast();
}

void UTeamLeadSubsystem::ModifyBurnout(float Delta)
{
	Burnout += Delta;
	ClampStats();
	OnStatsChanged.Broadcast();
}

void UTeamLeadSubsystem::ModifyCompanyStatus(float Delta)
{
	CompanyStatus += Delta;
	ClampStats();
	OnStatsChanged.Broadcast();
}

void UTeamLeadSubsystem::ModifyProductivity(float Delta)
{
	Productivity += Delta;
	ClampStats();
	OnStatsChanged.Broadcast();
}

FText UTeamLeadSubsystem::GetHealthStatus() const
{
	if (Health > 80)
		return FText::FromString(TEXT("Отличное"));
	if (Health > 60)
		return FText::FromString(TEXT("Хорошее"));
	if (Health > 40)
		return FText::FromString(TEXT("Неважное"));
	if (Health > 20)
		return FText::FromString(TEXT("Плохое"));
	if (Health > 0)
		return FText::FromString(TEXT("Отвратительное"));
	
	return FText::FromString(TEXT("Обморок"));
}

FText UTeamLeadSubsystem::GetBurnoutStatus() const
{
	if (Burnout < 20)
		return FText::FromString(TEXT("Отличное"));
	if (Burnout < 40)
		return FText::FromString(TEXT("Легкое раздражение от работы"));
	if (Burnout < 60)
		return FText::FromString(TEXT("Не хочется вставать по утрам"));
	if (Burnout < 80)
		return FText::FromString(TEXT("Работа вызывает отвращение"));
	if (Burnout < 100)
		return FText::FromString(TEXT("Близко к выгоранию"));
	
	return FText::FromString(TEXT("Выгорел"));
}

FText UTeamLeadSubsystem::GetCompanyStatus() const
{
	if (CompanyStatus > 80)
		return FText::FromString(TEXT("Отличное"));
	if (CompanyStatus > 60)
		return FText::FromString(TEXT("Начальник начинает что-то подозревать"));
	if (CompanyStatus > 40)
		return FText::FromString(TEXT("С вашим лидом ведутся разговоры"));
	if (CompanyStatus > 20)
		return FText::FromString(TEXT("Вот-вот вызовут к руководству"));
	if (CompanyStatus > 0)
		return FText::FromString(TEXT("Подписывают бумаги об увольнении"));
	
	return FText::FromString(TEXT("Уволен"));
}

FText UTeamLeadSubsystem::GetProductivityStatus() const
{
	return FText::FromString(FString::Printf(TEXT("%.1f %%"), Productivity));
}

void UTeamLeadSubsystem::ClampStats()
{
	Health = FMath::Clamp(Health, 0.0f, 100.0f);
	CompanyStatus = FMath::Clamp(CompanyStatus, 0.0f, 100.0f);
	Burnout = FMath::Clamp(Burnout, 0.0f, 100.0f);
	Productivity = FMath::Clamp(Productivity, 0.0f, 200.0f);
}

void UTeamLeadSubsystem::OnTimeChanged()
{
	if (TimeManager->GetCurrentDayOfWeek() == EGameDayOfWeek::Monday)
		DoWorkOnWeekend = false;
	
	CheckStartWorkDay();

	// Модифицируем здоровье по логике из TS
	if (AmIWorking)
		ModifyHealth(-6);
	else
		ModifyHealth(5);

	// Модифицируем выгорание по логике из TS
	if (AmIWorking && !TimeManager->IsWorkTime())
		ModifyBurnout(5);
}

void UTeamLeadSubsystem::CheckStartWorkDay()
{
	const int32 CurrentHour = TimeManager->GetCurrentHour();
	if (CurrentHour == 10)
	{
		if (TimeManager->IsWeekend() && !DoWorkOnWeekend)
			AmIWorking = false;
		else
			AmIWorking = true;
	}
}

void UTeamLeadSubsystem::ResetToInitialState_Implementation()
{
	Health = 100.0f;
	Burnout = 0.0f;
	CompanyStatus = 100.0f;
	Productivity = 100.0f;
	CurrentTask = nullptr;
	TaskArray.Empty();
	AmIWorking = true;
	DoWorkOnWeekend = false;
	
	OnStatsChanged.Broadcast();
}
