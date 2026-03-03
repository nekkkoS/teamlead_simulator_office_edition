// Fill out your copyright notice in the Description page of Project Settings.


#include "NothingToChatContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UNothingToChatContextMenu::NativeConstruct()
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

	MainBtn->OnClicked.AddDynamic(this, &UNothingToChatContextMenu::OnMainBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UNothingToChatContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void UNothingToChatContextMenu::OnMainBtnClicked()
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

void UNothingToChatContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}
