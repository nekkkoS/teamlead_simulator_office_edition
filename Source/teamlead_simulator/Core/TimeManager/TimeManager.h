// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "teamlead_simulator/Core/ResettableSubsystem/ResettableSubsystem.h"
#include "TimeManager.generated.h"

UENUM(BlueprintType)
enum class EGameDayOfWeek : uint8
{
	Monday    UMETA(DisplayName = "Monday"),
	Tuesday   UMETA(DisplayName = "Tuesday"),
	Wednesday UMETA(DisplayName = "Wednesday"),
	Thursday  UMETA(DisplayName = "Thursday"),
	Friday    UMETA(DisplayName = "Friday"),
	Saturday  UMETA(DisplayName = "Saturday"),
	Sunday    UMETA(DisplayName = "Sunday")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTimeChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDayOfWeekChanged);
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API UTimeManager : public UGameInstanceSubsystem, public IResettableSubsystem
{
	GENERATED_BODY()

protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

public:
	// Броадкастит каждый игровой час
	UPROPERTY(BlueprintAssignable)
	FOnTimeChanged OnTimeChanged;

	UPROPERTY(BlueprintAssignable)
	FOnDayOfWeekChanged OnDayOfWeekChanged;

	// Передвинуть время вперёд на указанное количество часов
	void AdvanceTime(const int32 Hours);

	// Передвинуть время до 10:00 следующего дня
	void AdvanceToNextDay();

	// Передвинуть время до 10:00 следующего рабочего дня (пропускает выходные)
	void AdvanceToNextWorkDay();

	// Проверить, является ли текущее время рабочим (10:00-18:00)
	bool IsWorkTime() const;

	// Проверить, является ли текущий день выходным
	bool IsWeekend() const;

	// Получить текущий день недели в виде строки
	FString GetDayOfWeekString() const;

	// Получить текущее время в формате "HH:00"
	FString GetTimeString() const;

	// Получить текущий день
	int32 GetCurrentDay() const { return CurrentDay; }

	// Получить кол-во дней до дедлайна
	int32 GetDaysBeforeDeadline() const { return DeadlineDay - CurrentDay; }

	// Получить текущий час
	int32 GetCurrentHour() const { return CurrentHour; }

	// Получить текущий день недели
	EGameDayOfWeek GetCurrentDayOfWeek() const { return CurrentDayOfWeek; }

	// Останавливаем движение времени по достижению конца игры
	// void StopTime() { IsTimeStopped = true; }
	void StopTime();
	
private:
	int32 CurrentDay = 1;
	int32 CurrentHour = 10; // Начинаем рабочий день в 10:00
	EGameDayOfWeek CurrentDayOfWeek = EGameDayOfWeek::Monday;
	const int32 DeadlineDay = 27; // Дедлайн через 26 дней

	bool IsTimeStopped = false;

private:
	// Обновляет текущий день недели на основе значения m_CurrentDay
	void UpdateDayOfWeek();

	// Реплей подсистемы
	virtual void ResetToInitialState_Implementation() override;
};
