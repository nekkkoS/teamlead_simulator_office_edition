// Fill out your copyright notice in the Description page of Project Settings.


#include "TimeWidget.h"

#include "Components/TextBlock.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"

void UTimeWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>())
	{
		TimeManager->OnTimeChanged.AddDynamic(this, &UTimeWidget::OnTimeChanged);
		UpdateTime(TimeManager); // Для установки времени в первый раз
	}
}

void UTimeWidget::UpdateTime(const UTimeManager* TimeManager) const
{
	check(TimeManager != nullptr);
	
	const FString TimeString = FString::Printf(TEXT("Февраль %d, %s"),
		TimeManager->GetCurrentDay(),
		*TimeManager->GetDayOfWeekString());

	GameDayAndDayOfWeekText->SetText(FText::FromString(TimeString));
	TimeText->SetText(FText::FromString(TimeManager->GetTimeString()));
}

void UTimeWidget::OnTimeChanged()
{
	const UTimeManager* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	if (!TimeManager)
		return;
	
	UpdateTime(TimeManager);
}
