// Fill out your copyright notice in the Description page of Project Settings.


#include "TutorialManager.h"

#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/GameReplaySubsystem/GameReplaySubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UTutorialManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UGameReplaySubsystem::StaticClass());
	Collection.InitializeDependency(UTimeManager::StaticClass());
	Super::Initialize(Collection);

	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);

	TimeManager->OnTimeChanged.AddDynamic(this, &UTutorialManager::OnTimeChanged);
}

void UTutorialManager::OnTimeChanged()
{
	if (!ShouldShowTutorial)
		return;
	
	const int32 CurrentDayNum = TimeManager->GetCurrentDay();
	const int32 CurrentHour = TimeManager->GetCurrentHour();
	if (ShouldShowTutorial && CurrentDayNum == 1 && CurrentHour == 18)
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
		HUDWidget->PlayFinishWorkDayTutorial();
	}
}

void UTutorialManager::ResetToInitialState_Implementation()
{
	ShouldShowTutorial = true;
	
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->StopFinishWorkDayTutorial();
}
