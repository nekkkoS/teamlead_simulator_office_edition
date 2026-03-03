// Fill out your copyright notice in the Description page of Project Settings.


#include "HabrContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/ContextMenus/FinishJob/FinishJobContextMenu.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UHabrContextMenu::NativeConstruct()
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

	ReadHabrBtn->OnClicked.AddDynamic(this, &UHabrContextMenu::ReadHabrBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UHabrContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void UHabrContextMenu::NativeDestruct()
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

	ReadHabrBtn->OnClicked.RemoveDynamic(this, &UHabrContextMenu::ReadHabrBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UHabrContextMenu::HandleBackgroundBtnClickedFromHUD);
	
	Super::NativeDestruct();
}

void UHabrContextMenu::ReadHabrBtnClicked()
{
	if (auto* StatsSubsystem = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>())
		StatsSubsystem->ModifyProductivity(5);

	if (auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>())
		TimeManager->AdvanceTime(1);

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->BlurOff();

	RemoveFromParent();
}

void UHabrContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}
