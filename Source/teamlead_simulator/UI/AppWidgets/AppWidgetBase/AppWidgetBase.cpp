// Fill out your copyright notice in the Description page of Project Settings.


#include "AppWidgetBase.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UAppWidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	CloseBtn->OnClicked.AddDynamic(this, &UAppWidgetBase::OnCloseButtonClicked);
}

void UAppWidgetBase::OnCloseButtonClicked()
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

	HUDWidget->ToggleWidget(nullptr);
}
