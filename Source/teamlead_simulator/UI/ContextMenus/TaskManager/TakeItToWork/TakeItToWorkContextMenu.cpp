// Fill out your copyright notice in the Description page of Project Settings.


#include "TakeItToWorkContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/AppWidgets/TaskManager/TableWidget/TableWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UTakeItToWorkContextMenu::SetTask(UTask* Task)
{
	if (!Task)
		return;

	TaskForThisWidget = Task;
}

void UTakeItToWorkContextMenu::NativeConstruct()
{
	Super::NativeConstruct();

	UTLSimHUDWidget* HUDWidget = GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UTakeItToWorkContextMenu::HandleBackgroundBtnClickedFromHUD);

	if (MainBtn)
		MainBtn->OnClicked.AddDynamic(this, &UTakeItToWorkContextMenu::MainBtnClicked);
}

void UTakeItToWorkContextMenu::NativeDestruct()
{
	UTLSimHUDWidget* HUDWidget = GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UTakeItToWorkContextMenu::HandleBackgroundBtnClickedFromHUD);
	
	if (MainBtn)
		MainBtn->OnClicked.RemoveDynamic(this, &UTakeItToWorkContextMenu::MainBtnClicked);
	
	Super::NativeDestruct();
}

UTLSimHUDWidget* UTakeItToWorkContextMenu::GetHUDWidget() const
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

void UTakeItToWorkContextMenu::MainBtnClicked()
{
	UTeamLeadSubsystem* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	if (!TeamLead)
		return;

	if (!TeamLead->IsAvailable())
		return;

	TeamLead->TakeTask(TaskForThisWidget);

	
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	if (UTableWidget* TaskSectionWidget = HUDWidget->GetTaskManagerTasksSectionWidget())
		TaskSectionWidget->UpdateTable();
	
	HUDWidget->BlurOff();
	RemoveFromParent();
}

void UTakeItToWorkContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}
