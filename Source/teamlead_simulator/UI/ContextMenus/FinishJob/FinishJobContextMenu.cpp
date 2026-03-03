// Fill out your copyright notice in the Description page of Project Settings.


#include "FinishJobContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/Core/TutorialManager/TutorialManager.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UFinishJobContextMenu::NativeConstruct()
{
	Super::NativeConstruct();

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	MainBtn->OnClicked.AddDynamic(this, &UFinishJobContextMenu::MainBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UFinishJobContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void UFinishJobContextMenu::NativeDestruct()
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
	
	MainBtn->OnClicked.RemoveDynamic(this, &UFinishJobContextMenu::MainBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UFinishJobContextMenu::HandleBackgroundBtnClickedFromHUD);
	Super::NativeDestruct();
}

void UFinishJobContextMenu::MainBtnClicked()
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

	HUDWidget->ToggleWidget(nullptr);

	// Стопаем туториал
	UTutorialManager* TutorialManager = GetGameInstance()->GetSubsystem<UTutorialManager>();
	TutorialManager->SetShouldShowTutorial(false);
	HUDWidget->StopFinishWorkDayTutorial();
	
	FinishCurrentWorkDay();
	ShowHUDNewDayReminder();
	RemoveFromParent();
}

void UFinishJobContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}

void UFinishJobContextMenu::ShowHUDNewDayReminder()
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

	HUDWidget->ShowNewDayReminder();
}

void UFinishJobContextMenu::FinishCurrentWorkDay() const
{
	if (auto* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>())
		TeamLead->SetAmIWorking(false);
	
	if (auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>())
		TimeManager->AdvanceToNextDay();
}
