// Fill out your copyright notice in the Description page of Project Settings.


#include "TeammateManager.h"

#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/GameReplaySubsystem/GameReplaySubsystem.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/AppWidgets/Chat/ChatWidget/ChatWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UTeammateManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency(UGameReplaySubsystem::StaticClass());
	Super::Initialize(Collection);

	CreateTeammates();
}

void UTeammateManager::CreateTeammate(const FTeammateInitData& InitData)
{
	UTeammate* Teammate = NewObject<UTeammate>(this);
	Teammate->Init(InitData);
	TeammatesArray.Add(Teammate);
}

void UTeammateManager::CreateTeammates()
{
	CreateTeammate({TEXT("NoName1"),TEXT("NoName1"),{},
		EProgrammerLevel::Junior,nullptr});
	CreateTeammate({TEXT("NoName2"),TEXT("NoName2"),{},
		EProgrammerLevel::Junior,nullptr});
	CreateTeammate({TEXT("NoName3"),TEXT("NoName3"),{},
		EProgrammerLevel::Junior,nullptr});
}

void UTeammateManager::ResetToInitialState_Implementation()
{
	TeammatesArray.Empty();
	CreateTeammates();

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;
	HUDWidget->Chat->ConnectTeammateToChatAgain();
}
