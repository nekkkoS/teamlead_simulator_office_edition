// Fill out your copyright notice in the Description page of Project Settings.


#include "StillEarlyContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UStillEarlyContextMenu::NativeConstruct()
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

	MainBtn->OnClicked.AddDynamic(this, &UStillEarlyContextMenu::MainBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UStillEarlyContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void UStillEarlyContextMenu::MainBtnClicked()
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

void UStillEarlyContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}
