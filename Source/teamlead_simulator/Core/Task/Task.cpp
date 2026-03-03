// Fill out your copyright notice in the Description page of Project Settings.


#include "Task.h"

#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"

void UTask::Init(const FString& NameIn, const int32& EstimatedHoursIn,
                 const TArray<EProgrammerSkillName>& RequiredSkillsIn)
{
	Name = NameIn;
	EstimatedHours = ClampToZero(EstimatedHoursIn);
	RemainingHours = EstimatedHoursIn;
	RequiredSkills = RequiredSkillsIn;
}

void UTask::AssigneeTo(UTeammate* Teammate)
{
	if (ResponsibleProgrammer || IsTeamLeadResponsible)
		return; // У этой таски уже есть ответственный программист

	ResponsibleProgrammer = Teammate;
}

void UTask::SubmitForReview()
{
	check(Status == ETaskStatus::InDevelopment || Status == ETaskStatus::InProduction);
	if (const UTimeManager* TimeManager = GetWorld()->GetGameInstance()->GetSubsystem<UTimeManager>())
	{
		const FString Day = TimeManager->GetDayOfWeekString();
		const FString Time = TimeManager->GetTimeString();
		TimeWhenTaskSubmitInReview = FString::Printf(TEXT("%s, %s"), *Day, *Time);
	}
	
	SetStatus(ETaskStatus::InReview);
}

FString UTask::GetStatusString() const
{
	switch (Status)
	{
	case ETaskStatus::New:return TEXT("Новое");
	case ETaskStatus::InDevelopment: return TEXT("В работе");
	case ETaskStatus::InReview: return TEXT("Отдано на ревью");
	case ETaskStatus::InTesting: return TEXT("Тестируется");
	case ETaskStatus::InProduction: return TEXT("Завершено");
	
	default: return "Unknown";
	}
}

void UTask::SetStatus(const ETaskStatus NewStatus)
{
	Status = NewStatus;
}

void UTask::SetDeveloperStuckHours(const int32 Hours)
{
	DeveloperStuckHours = ClampToZero(Hours);
	MaxDeveloperStuckHours = FMath::Max(MaxDeveloperStuckHours, DeveloperStuckHours);
}

void UTask::IncreaseAdditionalHours(const int32 Hours)
{
	AdditionalHours = ClampToZero(Hours);
	MaxAdditionalHours = FMath::Max(MaxAdditionalHours, AdditionalHours);
}
