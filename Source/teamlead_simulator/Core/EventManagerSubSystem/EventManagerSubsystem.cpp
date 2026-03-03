// Fill out your copyright notice in the Description page of Project Settings.


#include "EventManagerSubsystem.h"

#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"

void UEventManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	// EventManager зависит от этих подсистем
	Collection.InitializeDependency(UTimeManager::StaticClass());
	Collection.InitializeDependency(UTeamLeadSubsystem::StaticClass());

	Super::Initialize(Collection);

	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);

	LeadStatsManager = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	check(LeadStatsManager);

	TimeManager->OnTimeChanged.AddDynamic(this, &UEventManagerSubsystem::OnTimeChanged);
}

void UEventManagerSubsystem::Deinitialize()
{
	TimeManager->OnTimeChanged.RemoveDynamic(this, &UEventManagerSubsystem::OnTimeChanged);
	
	Super::Deinitialize();
}

void UEventManagerSubsystem::OnTimeChanged()
{
	ChangeTeamLeadStats();
}

void UEventManagerSubsystem::ChangeTeamLeadStats()
{
	const EGameDayOfWeek CurrentDayOfWeek = TimeManager->GetCurrentDayOfWeek();
	const int32 CurrentHour = TimeManager->GetCurrentHour();

	// Дейлик
	if (!(CurrentDayOfWeek == EGameDayOfWeek::Saturday || CurrentDayOfWeek == EGameDayOfWeek::Sunday) &&
		CurrentHour == 11)
	{
		if (!DidAttendDaylyk)
			LeadStatsManager->ModifyCompanyStatus(-10);

		DidAttendDaylyk = false;
	}

	// Созвон 1 на 1
	if ((CurrentDayOfWeek == EGameDayOfWeek::Monday || CurrentDayOfWeek == EGameDayOfWeek::Wednesday ||
		CurrentDayOfWeek == EGameDayOfWeek::Friday) && CurrentHour == 15)
	{
		if (!DidAttendOneOnOne)
			LeadStatsManager->ModifyCompanyStatus(-10);

		DidAttendOneOnOne = false;
	}

	// Собес
	if (CurrentDayOfWeek == EGameDayOfWeek::Wednesday && CurrentHour == 17)  // TODO: Возможен баг с CurrentHour, проверить, что всё чётко.
	{
		if (!DidAttendInterview)
			LeadStatsManager->ModifyCompanyStatus(-15);

		DidAttendInterview = false;
	}

	// TeamLead Sync
	if (CurrentDayOfWeek == EGameDayOfWeek::Tuesday && CurrentHour == 15)
	{
		if (!DidAttendTeamLeadSync)
			LeadStatsManager->ModifyCompanyStatus(-15);

		DidAttendTeamLeadSync = false;
	}
}
