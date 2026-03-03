// Fill out your copyright notice in the Description page of Project Settings.


#include "YouTubeContextMenu.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UYouTubeContextMenu::NativeConstruct()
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

	WatchYoutubeBtn->OnClicked.AddDynamic(this, &UYouTubeContextMenu::WatchYoutubeBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UYouTubeContextMenu::HandleBackgroundBtnClickedFromHUD);
}

void UYouTubeContextMenu::NativeDestruct()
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

	WatchYoutubeBtn->OnClicked.RemoveDynamic(this, &UYouTubeContextMenu::WatchYoutubeBtnClicked);
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UYouTubeContextMenu::HandleBackgroundBtnClickedFromHUD);
	
	Super::NativeDestruct();
}

void UYouTubeContextMenu::WatchYoutubeBtnClicked()
{
	if (auto* StatsSubsystem = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>())
		StatsSubsystem->ModifyBurnout(-20);

	if (auto* TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>())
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

void UYouTubeContextMenu::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}
