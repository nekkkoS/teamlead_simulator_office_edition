// Fill out your copyright notice in the Description page of Project Settings.


#include "TransferredToQAContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UTransferredToQAContextMenu::NativeConstruct()
{
	Super::NativeConstruct();

	UTLSimHUDWidget* HUDWidget = GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UTransferredToQAContextMenu::HandleBackgroundBtnClickedFromHUD);

	if (MainBtn)
		MainBtn->OnClicked.AddDynamic(this, &UTransferredToQAContextMenu::MainBtnClicked);
}

void UTransferredToQAContextMenu::NativeDestruct()
{
	UTLSimHUDWidget* HUDWidget = GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UTransferredToQAContextMenu::HandleBackgroundBtnClickedFromHUD);

	if (MainBtn)
		MainBtn->OnClicked.RemoveDynamic(this, &UTransferredToQAContextMenu::MainBtnClicked);
	
	Super::NativeDestruct();
}

UTLSimHUDWidget* UTransferredToQAContextMenu::GetHUDWidget() const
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

void UTransferredToQAContextMenu::MainBtnClicked()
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

void UTransferredToQAContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}
