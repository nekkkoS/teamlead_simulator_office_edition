// Fill out your copyright notice in the Description page of Project Settings.


#include "TaskHasNotYetTakenUpContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UTaskHasNotYetTakenUpContextMenu::NativeConstruct()
{
	Super::NativeConstruct();

	UTLSimHUDWidget* HUDWidget = GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UTaskHasNotYetTakenUpContextMenu::HandleBackgroundBtnClickedFromHUD);

	if (MainBtn)
		MainBtn->OnClicked.AddDynamic(this, &UTaskHasNotYetTakenUpContextMenu::MainBtnClicked);
}

void UTaskHasNotYetTakenUpContextMenu::NativeDestruct()
{
	UTLSimHUDWidget* HUDWidget = GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UTaskHasNotYetTakenUpContextMenu::HandleBackgroundBtnClickedFromHUD);

	if (MainBtn)
		MainBtn->OnClicked.RemoveDynamic(this, &UTaskHasNotYetTakenUpContextMenu::MainBtnClicked);
	
	Super::NativeDestruct();
}

UTLSimHUDWidget* UTaskHasNotYetTakenUpContextMenu::GetHUDWidget() const
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return nullptr;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return nullptr;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return nullptr;

	return HUDWidget;
}

void UTaskHasNotYetTakenUpContextMenu::MainBtnClicked()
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

	HUDWidget->BlurOff();
	RemoveFromParent();
}

void UTaskHasNotYetTakenUpContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}
