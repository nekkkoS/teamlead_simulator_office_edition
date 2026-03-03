// Fill out your copyright notice in the Description page of Project Settings.


#include "TLSimPlayerController.h"

#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TeammateManager/TeammateManager.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"

void ATLSimPlayerController::BeginPlay()
{
	Super::BeginPlay();

	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager != nullptr);
}

void ATLSimPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (InputComponent)
	{
		/*InputComponent->BindAction("One", IE_Pressed, this, &ATLSimPlayerController::AdvanceOneHour);
		InputComponent->BindAction("Three", IE_Pressed, this, &ATLSimPlayerController::FinishCurrentDay);
		InputComponent->BindAction("Five", IE_Pressed, this, &ATLSimPlayerController::DowngradeStat);
		InputComponent->BindAction("Six", IE_Pressed, this, &ATLSimPlayerController::UpgradeStat);
		InputComponent->BindAction("Seven", IE_Pressed, this, &ATLSimPlayerController::TestSomething);*/
	}
}

void ATLSimPlayerController::DowngradeStat()
{
	UTeamLeadSubsystem* StatsSubsystem = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	if (StatsSubsystem)
		StatsSubsystem->ModifyProductivity(-10);
}

void ATLSimPlayerController::UpgradeStat()
{
	UTeamLeadSubsystem* StatsSubsystem = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	if (StatsSubsystem)
		StatsSubsystem->ModifyProductivity(10);
}

void ATLSimPlayerController::TestSomething()
{
}

void ATLSimPlayerController::AdvanceOneHour()
{
	AdvanceTime(1);
}

void ATLSimPlayerController::FinishCurrentDay()
{
	check(TimeManager != nullptr);

	if (TimeManager->IsWeekend() && !ShouldWorkOnWeekend)
	{
		TimeManager->AdvanceToNextWorkDay();
		return;
	}

	TimeManager->AdvanceToNextDay();
}

void ATLSimPlayerController::AdvanceTime(const int32 Hours)
{
	check(TimeManager != nullptr);

	if (!TimeManager->IsWorkTime() && !ShouldWorkAtNight)
	{
		TimeManager->AdvanceToNextDay();
		return;
	}

	TimeManager->AdvanceTime(Hours);
}
