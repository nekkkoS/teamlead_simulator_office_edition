// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TLSimPlayerController.generated.h"

class UAppWidgetBase;
class UTimeManager;
/**
 * 
 */
UCLASS()
class TEAMLEAD_SIMULATOR_API ATLSimPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	void DowngradeStat();
	void UpgradeStat();

	//---------------------- Для временных тестов ----------------------

	void TestSomething();

	//---------------------- Тестирование времени ----------------------

	void AdvanceOneHour();

	// Аналог кнопки "Завершить рабочий день"
	void FinishCurrentDay();

	// Аналог механизма "Работать"
	void AdvanceTime(const int32 Hours);

	UPROPERTY()
	UTimeManager* TimeManager;

	bool ShouldWorkAtNight = true;

	bool ShouldWorkOnWeekend = true;
};
