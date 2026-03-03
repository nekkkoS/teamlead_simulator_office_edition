// Fill out your copyright notice in the Description page of Project Settings.


#include "StartWidget.h"

#include "Components/Button.h"
#include "Components/Spacer.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/StartGameManager/StartGameManager.h"
#include "teamlead_simulator/Core/TaskManager/TaskManager.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/Core/TeammateManager/TeammateManager.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"
#include "teamlead_simulator/UI/TeammateCardWidget/TeammateCardWidget.h"

void UStartWidget::NativeConstruct()
{
	Super::NativeConstruct();

	BuildTeamBtn->OnClicked.AddDynamic(this, &UStartWidget::OnBuildTeamBtnClicked);
	RandomTeammateSkillsBtn->OnClicked.AddDynamic(this, &UStartWidget::OnRandomTeammateSkillsBtnClicked);
	ContinueBtn->OnClicked.AddDynamic(this, &UStartWidget::OnContinueBtnClicked);
	StartSprintBtn->OnClicked.AddDynamic(this, &UStartWidget::OnStartSprintBtnClicked);

	ContinueBtn->SetIsEnabled(false);
	
	BlurOnAndBlockBackground();
	CreateTeammateCards();
	SetupDeadlineAndBacklogText();
}

void UStartWidget::NativeDestruct()
{
	BuildTeamBtn->OnClicked.RemoveDynamic(this, &UStartWidget::OnBuildTeamBtnClicked);
	ContinueBtn->OnClicked.RemoveDynamic(this, &UStartWidget::OnContinueBtnClicked);
	StartSprintBtn->OnClicked.RemoveDynamic(this, &UStartWidget::OnStartSprintBtnClicked);
	
	Super::NativeDestruct();
}

void UStartWidget::Show()
{
	BlurOnAndBlockBackground();
	SetVisibility(ESlateVisibility::Visible);
}

void UStartWidget::OnBuildTeamBtnClicked()
{
	if (FirstVertBox && SecondVertBox && ThirdVertBox)
	{
		FirstVertBox->SetVisibility(ESlateVisibility::Hidden);
		SecondVertBox->SetVisibility(ESlateVisibility::Visible);
	}
}

void UStartWidget::OnContinueBtnClicked()
{
	UTeammateManager* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	if (!TeammateManager)
		return;

	for (int32 i = 0; i < SelectedTeammateCards.Num(); i++)
	{
		const FTeammateInitData& TeammateInitData = SelectedTeammateCards[i]->GetTeammateInfo();
		TeammateManager->TeammatesArray[i]->UpdateData(TeammateInitData);
	}
	
	if (FirstVertBox && SecondVertBox && ThirdVertBox)
	{
		SecondVertBox->SetVisibility(ESlateVisibility::Hidden);
		ThirdVertBox->SetVisibility(ESlateVisibility::Visible);
	}

	const UStartGameManager* StartManager = GetGameInstance()->GetSubsystem<UStartGameManager>();
	if (!StartManager)
		return;
	StartManager->OnTeammatesDataUpdated.Broadcast();
}

void UStartWidget::OnStartSprintBtnClicked()
{
	if (FirstVertBox && SecondVertBox && ThirdVertBox)
	{
		SetVisibility(ESlateVisibility::Collapsed);
		ThirdVertBox->SetVisibility(ESlateVisibility::Hidden);
		FirstVertBox->SetVisibility(ESlateVisibility::Visible);
		BlurOffAndUnlockBackground();
	}
}

void UStartWidget::OnRandomTeammateSkillsBtnClicked()
{
	for (UTeammateCardWidget* Card : TeammateCards)
	{
		if (!Card)
			continue;
		
		FTeammateInitData NewTeammateInfo = Card->GetTeammateInfo();
		UTeammateCardWidget::AssignRandomSkills(NewTeammateInfo, 3);
		Card->SetNewSkills(NewTeammateInfo);
		Card->SetSkillsText();
	}
}

void UStartWidget::SetupDeadlineAndBacklogText() const
{
	// До дедлайна X дней
	UTimeManager* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	if (TimeManager)
	{
		const int32 Days = TimeManager->GetDaysBeforeDeadline();

		const FString DayWord =
			(Days % 10 == 1 && Days % 100 != 11) ? TEXT("день") :
			(Days % 10 >= 2 && Days % 10 <= 4 &&
			 (Days % 100 < 10 || Days % 100 >= 20)) ? TEXT("дня") :
			TEXT("дней");

		DaysBeforeDeadlineText->SetText(FText::FromString(
			FString::Printf(TEXT("До дедлайна %d %s."), Days, *DayWord))
			);
	}

	// В беклоге X задач
	UTaskManager* TaskManager = GetGameInstance()->GetSubsystem<UTaskManager>();
	if (TaskManager)
	{
		const int32 Count = TaskManager->GetAllTasks().Num();
		const TCHAR* TaskWord =
		(Count % 10 == 1 && Count % 100 != 11) ? TEXT("задача") :
		(Count % 10 >= 2 && Count % 10 <= 4 &&
		 (Count % 100 < 10 || Count % 100 >= 20)) ? TEXT("задачи") :
		TEXT("задач");
		
		InBackLogText->SetText(FText::FromString(FString::Printf(TEXT("В беклоге %d %s."), Count, TaskWord)));
	}
}

void UStartWidget::BlurOnAndBlockBackground() const
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->BlockClickOnBackGroundBtn();
	HUDWidget->BlurOn();
}

void UStartWidget::BlurOffAndUnlockBackground() const
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->UnlockClickOnBackGroundBtn();
	HUDWidget->BlurOff();
}

void UStartWidget::CreateTeammateCards()
{
	for (int32 i = 0; i < TeammateCardClasses.Num(); ++i)
	{
		if (!TeammateCardClasses[i])
			continue;

		UTeammateCardWidget* Card = CreateWidget<UTeammateCardWidget>(GetWorld(), TeammateCardClasses[i]);
		if (!Card)
			continue;
		
		Card->OnCardClicked.AddUObject(this, &UStartWidget::HandleCardClicked);
		TeammateCards.Add(Card);

		// Раскладываем по колонкам
		switch (i % 4)
		{
		case 0:
			CardsVertBoxColumn1->AddChild(Card);
			break;
		case 1:
			CardsVertBoxColumn2->AddChild(Card);
			break;
		case 2:
			CardsVertBoxColumn3->AddChild(Card);
			break;
		case 3:
			CardsVertBoxColumn4->AddChild(Card);
			break;
		}
	}
}

void UStartWidget::HandleCardClicked(UTeammateCardWidget* Card)
{
	if (!Card)
		return;
	
	if (SelectedTeammateCards.Contains(Card))
	{
		SelectedTeammateCards.Remove(Card);
		Card->SetSelected(false);
	}
	else
	{
		if (SelectedTeammateCards.Num() >= 3)
			return;

		SelectedTeammateCards.Add(Card);
		Card->SetSelected(true);
	}

	UpdateCardsAndContinueButton();
	UpdateSelectedTeammatesCountText();
}

void UStartWidget::UpdateCardsAndContinueButton()
{
	const int32 SelectedCount = SelectedTeammateCards.Num();
	const bool bExactlyThreeSelected = (SelectedCount == 3);

	ContinueBtn->SetIsEnabled(bExactlyThreeSelected);

	for (UTeammateCardWidget* Card : TeammateCards)
	{
		if (!Card)
			continue;

		const bool bIsSelected = SelectedTeammateCards.Contains(Card);
		if (bExactlyThreeSelected)
		{
			// Когда выбрано 3:
			// - выбранные остаются кликабельны
			// - остальные блокируются
			Card->SetCardEnabled(bIsSelected);
		}
		else
		{
			// Когда выбрано меньше 3:
			// все карточки кликабельны
			Card->SetCardEnabled(true);
		}
	}
}

void UStartWidget::UpdateSelectedTeammatesCountText() const
{
	if (!SelectedTeammatesCountText)
		return;

	const int32 Count = SelectedTeammateCards.Num();
	SelectedTeammatesCountText->SetText(FText::AsNumber(Count));
}
