// Fill out your copyright notice in the Description page of Project Settings.


#include "GoToCodeEditorContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UGoToCodeEditorContextMenu::NativeConstruct()
{
	Super::NativeConstruct();

	UTLSimHUDWidget* HUDWidget = GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UGoToCodeEditorContextMenu::HandleBackgroundBtnClickedFromHUD);

	if (MainBtn)
		MainBtn->OnClicked.AddDynamic(this, &UGoToCodeEditorContextMenu::MainBtnClicked);
}

void UGoToCodeEditorContextMenu::NativeDestruct()
{
	if (MainBtn)
		MainBtn->OnClicked.RemoveDynamic(this, &UGoToCodeEditorContextMenu::MainBtnClicked);
	
	Super::NativeDestruct();
}

UTLSimHUDWidget* UGoToCodeEditorContextMenu::GetHUDWidget() const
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

void UGoToCodeEditorContextMenu::MainBtnClicked()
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
	HUDWidget->ToggleWidget(HUDWidget->GetCodeEditor());
	RemoveFromParent();
}

void UGoToCodeEditorContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}
