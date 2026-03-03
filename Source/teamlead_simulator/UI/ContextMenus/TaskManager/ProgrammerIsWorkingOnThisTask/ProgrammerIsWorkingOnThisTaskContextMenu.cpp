// Fill out your copyright notice in the Description page of Project Settings.


#include "ProgrammerIsWorkingOnThisTaskContextMenu.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UProgrammerIsWorkingOnThisTaskContextMenu::SetResponsibleProgrammerName(const FString& ResponsibleProgrammerNameIn)
{
	ResponsibleProgrammerName = ResponsibleProgrammerNameIn;
}

void UProgrammerIsWorkingOnThisTaskContextMenu::NativeConstruct()
{
	Super::NativeConstruct();

	UTLSimHUDWidget* HUDWidget= GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UProgrammerIsWorkingOnThisTaskContextMenu::HandleBackgroundBtnClickedFromHUD);

	if (MainBtn)
		MainBtn->OnClicked.AddDynamic(this, &UProgrammerIsWorkingOnThisTaskContextMenu::MainBtnClicked);

	if (DescriptionText)
		DescriptionText->SetText(FText::FromString(TEXT("Над этой задачей сейчас работает " + ResponsibleProgrammerName)));
}

void UProgrammerIsWorkingOnThisTaskContextMenu::NativeDestruct()
{
	if (MainBtn)
		MainBtn->OnClicked.RemoveDynamic(this, &UProgrammerIsWorkingOnThisTaskContextMenu::MainBtnClicked);

	UTLSimHUDWidget* HUDWidget= GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UProgrammerIsWorkingOnThisTaskContextMenu::HandleBackgroundBtnClickedFromHUD);
	
	Super::NativeDestruct();
}

UTLSimHUDWidget* UProgrammerIsWorkingOnThisTaskContextMenu::GetHUDWidget() const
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

void UProgrammerIsWorkingOnThisTaskContextMenu::MainBtnClicked()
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

void UProgrammerIsWorkingOnThisTaskContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}
