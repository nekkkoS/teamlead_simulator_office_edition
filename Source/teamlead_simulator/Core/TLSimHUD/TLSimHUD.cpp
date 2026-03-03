// Fill out your copyright notice in the Description page of Project Settings.


#include "TLSimHUD.h"

#include "Blueprint/UserWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

ATLSimHUD::ATLSimHUD()
{
	static ConstructorHelpers::FClassFinder<UUserWidget> WBP_HUDWidgetClass(TEXT("/Game/UI/WBP_TLSimHUD"));
	if (WBP_HUDWidgetClass.Succeeded())
		HUDWidgetClass = WBP_HUDWidgetClass.Class;
}

void ATLSimHUD::BeginPlay()
{
	Super::BeginPlay();

	check(HUDWidgetClass != nullptr);
	HUDWidget = CreateWidget<UTLSimHUDWidget>(GetWorld(), HUDWidgetClass);
	check(HUDWidget != nullptr);
	HUDWidget->AddToViewport();
}

UTLSimHUDWidget* ATLSimHUD::GetHUDWidget()
{
	check(HUDWidget != nullptr);
	return HUDWidget;
}
