// Fill out your copyright notice in the Description page of Project Settings.


#include "OfflineContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UOfflineContextMenu::NativeConstruct()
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

	MainBtn->OnClicked.AddDynamic(this, &UOfflineContextMenu::OnMainBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UOfflineContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void UOfflineContextMenu::OnMainBtnClicked()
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

void UOfflineContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}
