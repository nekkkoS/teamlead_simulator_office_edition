// Fill out your copyright notice in the Description page of Project Settings.


#include "OpenTaskManagerForNextTaskWidget.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UOpenTaskManagerForNextTaskWidget::NativeConstruct()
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

	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UOpenTaskManagerForNextTaskWidget::HandleBackgroundBtnClickedFromHUD);
	OpenTaskManagerBtn->OnClicked.AddDynamic(this, &UOpenTaskManagerForNextTaskWidget::OpenTaskManagerBtnClicked);
	ThinkAgainBtn->OnClicked.AddDynamic(this, &UOpenTaskManagerForNextTaskWidget::ThinkAgainBtnClicked);
}

void UOpenTaskManagerForNextTaskWidget::NativeDestruct()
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

	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UOpenTaskManagerForNextTaskWidget::HandleBackgroundBtnClickedFromHUD);
	OpenTaskManagerBtn->OnClicked.RemoveDynamic(this, &UOpenTaskManagerForNextTaskWidget::OpenTaskManagerBtnClicked);
	ThinkAgainBtn->OnClicked.RemoveDynamic(this, &UOpenTaskManagerForNextTaskWidget::ThinkAgainBtnClicked);
	Super::NativeDestruct();
}

void UOpenTaskManagerForNextTaskWidget::OpenTaskManagerBtnClicked()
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

	HUDWidget->ToggleWidget(HUDWidget->GetTaskManager());
	
	BlurOffAndRemoveWidget();
}

void UOpenTaskManagerForNextTaskWidget::ThinkAgainBtnClicked()
{
	BlurOffAndRemoveWidget();
}

void UOpenTaskManagerForNextTaskWidget::BlurOffAndRemoveWidget()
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

void UOpenTaskManagerForNextTaskWidget::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}
