// Fill out your copyright notice in the Description page of Project Settings.


#include "HelpTeammateContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/Core/TeammateManager/TeammateManager.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UHelpTeammateContextMenu::NativeConstruct()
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

	MainBtn->OnClicked.AddDynamic(this, &UHelpTeammateContextMenu::OnMainBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UHelpTeammateContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void UHelpTeammateContextMenu::OnMainBtnClicked()
{
	const auto* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	if (!TeammateManager)
		return;

	const UTeammate* Teammate = nullptr;
	if (NumChatConnected == 1)
		Teammate = TeammateManager->TeammatesArray[0];
	else if (NumChatConnected == 2)
		Teammate = TeammateManager->TeammatesArray[1];
	else if (NumChatConnected == 3)
		Teammate = TeammateManager->TeammatesArray[2];
	else
		UE_LOG(LogTemp, Error, TEXT("Error in UHelpTeammateContextMenu::OnMainBtnClicked()"));
	
	if (!Teammate)
		return;

	auto* StuckTask = Teammate->GetCurrentTask();
	if (!StuckTask)
		return;
	
	StuckTask->SetDeveloperStuckHours(0);
	
	OnSendCallUpWgtInChat.Broadcast(NumChatConnected);

	auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	if (!TimeManager)
		return;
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

void UHelpTeammateContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}
