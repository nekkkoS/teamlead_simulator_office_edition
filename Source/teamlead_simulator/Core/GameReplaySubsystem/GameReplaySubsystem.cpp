// Fill out your copyright notice in the Description page of Project Settings.


#include "GameReplaySubsystem.h"

#include "teamlead_simulator/Core/ResettableSubsystem/ResettableSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"

void UGameReplaySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UTimeManager::StaticClass());
	Super::Initialize(Collection);
}

void UGameReplaySubsystem::ReplayGame() const
{
	UGameInstance* GI = GetGameInstance();
	check(GI);
	GI->ForEachSubsystem<UGameInstanceSubsystem>(
		[this](UGameInstanceSubsystem* Subsystem)
		{
			if (Subsystem->GetClass()->ImplementsInterface(UResettableSubsystem::StaticClass()))
			{
				IResettableSubsystem::Execute_ResetToInitialState(Subsystem);
			}
		}
	);

	const UTimeManager* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);
	TimeManager->OnTimeChanged.Broadcast();
	TimeManager->OnDayOfWeekChanged.Broadcast();
}
