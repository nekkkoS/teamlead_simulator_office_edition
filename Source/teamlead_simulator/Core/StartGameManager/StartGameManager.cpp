// Fill out your copyright notice in the Description page of Project Settings.


#include "StartGameManager.h"

#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/GameReplaySubsystem/GameReplaySubsystem.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/AppWidgets/Chat/ChatWidget/ChatWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"
#include "teamlead_simulator/UI/StartWidget/StartWidget.h"

void UStartGameManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UGameReplaySubsystem::StaticClass());
	Super::Initialize(Collection);
}

void UStartGameManager::ShowStartWidgetInHUD() const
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
	HUDWidget->StartWidget->Show();
}

void UStartGameManager::ClearChatHistory() const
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
	HUDWidget->Chat->ClearChatHistory();
}

void UStartGameManager::ResetToInitialState_Implementation()
{
	ClearChatHistory();
	ShowStartWidgetInHUD();
}
