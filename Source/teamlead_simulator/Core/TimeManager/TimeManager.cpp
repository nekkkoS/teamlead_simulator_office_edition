// Fill out your copyright notice in the Description page of Project Settings.


#include "TimeManager.h"

#include "teamlead_simulator/Core/GameReplaySubsystem/GameReplaySubsystem.h"

void UTimeManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UGameReplaySubsystem::StaticClass());
	Super::Initialize(Collection);
}

void UTimeManager::AdvanceTime(const int32 Hours)
{
	check(Hours >= 0);

	for (int32 i = 0; i < Hours; ++i)
	{
		if (IsTimeStopped)
			return;
		
		CurrentHour++;

		int32 DaysToAdd = 0;
		if (CurrentHour >= 24)
		{
			CurrentHour = 0;
			DaysToAdd = 1;
		}

		if (DaysToAdd > 0)
		{
			CurrentDay += DaysToAdd;
			UpdateDayOfWeek();
		}
		
		OnTimeChanged.Broadcast();
	}
}

void UTimeManager::AdvanceToNextDay()
{
	// Если сейчас 10:00 или позже, переходим на следующий день
	if (CurrentHour >= 10)
		AdvanceTime(24 - (CurrentHour - 10));
	else
		AdvanceTime(10 - CurrentHour);
}

void UTimeManager::AdvanceToNextWorkDay()
{
	// Сначала переходим на 10:00 следующего дня
	AdvanceToNextDay();
    
	// Пропускаем выходные
	while (IsWeekend())
		AdvanceTime(24); // Переходим на следующий день
}

bool UTimeManager::IsWorkTime() const
{
	return CurrentHour > 10 && CurrentHour <= 18;
}

bool UTimeManager::IsWeekend() const
{
	return CurrentDayOfWeek == EGameDayOfWeek::Saturday || 
		   CurrentDayOfWeek == EGameDayOfWeek::Sunday;
}

FString UTimeManager::GetDayOfWeekString() const
{
	switch (CurrentDayOfWeek)
	{
	case EGameDayOfWeek::Monday:    return TEXT("Понедельник");
	case EGameDayOfWeek::Tuesday:   return TEXT("Вторник");
	case EGameDayOfWeek::Wednesday: return TEXT("Среда");
	case EGameDayOfWeek::Thursday:  return TEXT("Четверг");
	case EGameDayOfWeek::Friday:    return TEXT("Пятница");
	case EGameDayOfWeek::Saturday:  return TEXT("Суббота");
	case EGameDayOfWeek::Sunday:    return TEXT("Воскресенье");
	default:                        return TEXT("");
	}
}

FString UTimeManager::GetTimeString() const
{
	return FString::Printf(TEXT("%02d:00"), CurrentHour);
}

void UTimeManager::StopTime()
{
	IsTimeStopped = true;
}

void UTimeManager::UpdateDayOfWeek()
{
	int32 DayIndex = (CurrentDay - 1) % 7;
	CurrentDayOfWeek = static_cast<EGameDayOfWeek>(DayIndex);

	OnDayOfWeekChanged.Broadcast();
}

void UTimeManager::ResetToInitialState_Implementation()
{
	CurrentDay = 1;
	CurrentHour = 10;
	CurrentDayOfWeek = EGameDayOfWeek::Monday;
	IsTimeStopped = false;
}