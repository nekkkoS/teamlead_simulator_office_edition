// Fill out your copyright notice in the Description page of Project Settings.


#include "OneOnOneBtnWgt.h"

#include "Components/TextBlock.h"
#include "teamlead_simulator/Core/StartGameManager/StartGameManager.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/Core/TeammateManager/TeammateManager.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"

void UOneOnOneBtnWgt::NativeConstruct()
{
	Super::NativeConstruct();

	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);

	TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	check(TeammateManager);

	if (TimeManager)
		TimeManager->OnDayOfWeekChanged.AddDynamic(this, &UOneOnOneBtnWgt::OnDayOfWeekChanged);

	if (!TimeManager || !TeammateManager)
		return;

	const EGameDayOfWeek DayOfWeek = TimeManager->GetCurrentDayOfWeek();
	if (DayOfWeek == EGameDayOfWeek::Monday)
		EventNameText->SetText(FText::FromString(TEXT("Созвон с " + TeammateManager->TeammatesArray[0]->GetTeammateNameInTvoritPadezh())));

	UStartGameManager* StartManager = GetGameInstance()->GetSubsystem<UStartGameManager>();
	check(StartManager);
	StartManager->OnTeammatesDataUpdated.AddDynamic(this, &UOneOnOneBtnWgt::UpdateEventNameText);
}

void UOneOnOneBtnWgt::NativeDestruct()
{
	if (TimeManager)
		TimeManager->OnTimeChanged.RemoveDynamic(this, &UOneOnOneBtnWgt::OnDayOfWeekChanged);
	
	Super::NativeDestruct();
}

void UOneOnOneBtnWgt::OnDayOfWeekChanged()
{
	if (!TimeManager || !TeammateManager || TeammateManager->TeammatesArray.IsEmpty())
		return;
	
	const EGameDayOfWeek DayOfWeek = TimeManager->GetCurrentDayOfWeek();
	if (DayOfWeek == EGameDayOfWeek::Monday)
		EventNameText->SetText(FText::FromString(TEXT("Созвон с " + TeammateManager->TeammatesArray[0]->GetTeammateNameInTvoritPadezh())));
	else if (DayOfWeek == EGameDayOfWeek::Wednesday)
		EventNameText->SetText(FText::FromString(TEXT("Созвон с " + TeammateManager->TeammatesArray[1]->GetTeammateNameInTvoritPadezh())));
	else if (DayOfWeek == EGameDayOfWeek::Friday)
		EventNameText->SetText(FText::FromString(TEXT("Созвон с " + TeammateManager->TeammatesArray[2]->GetTeammateNameInTvoritPadezh())));
}

void UOneOnOneBtnWgt::UpdateEventNameText()
{
	const EGameDayOfWeek DayOfWeek = TimeManager->GetCurrentDayOfWeek();
	if (DayOfWeek == EGameDayOfWeek::Monday)
		EventNameText->SetText(FText::FromString(TEXT("Созвон с " + TeammateManager->TeammatesArray[0]->GetTeammateNameInTvoritPadezh())));
}
