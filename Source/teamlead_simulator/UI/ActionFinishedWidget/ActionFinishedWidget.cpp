// Fill out your copyright notice in the Description page of Project Settings.


#include "ActionFinishedWidget.h"

#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UActionFinishedWidget::SetActionFinishedText(const FText& NewText) const
{
	if (ActionFinishedText)
		ActionFinishedText->SetText(NewText);
}

void UActionFinishedWidget::SetOuterBorderColorYellow() const
{
	if (!OuterBorder)
		return;

	const FLinearColor RedColor = FLinearColor(FColor::FromHex(TEXT("#FFEB3B")));
	OuterBorder->SetBrushColor(RedColor);
}

void UActionFinishedWidget::SetOuterBorderColorRed() const
{
	if (!OuterBorder)
		return;

	const FLinearColor RedColor = FLinearColor(FColor::FromHex(TEXT("#FF6161FF")));
	OuterBorder->SetBrushColor(RedColor);
}

void UActionFinishedWidget::SetOuterBorderColorGreen() const
{
	if (!OuterBorder)
		return;

	const FLinearColor GreenColor = FLinearColor(FColor::FromHex(TEXT("#61FF61FF")));
	OuterBorder->SetBrushColor(GreenColor);
}

void UActionFinishedWidget::NativeConstruct()
{
	Super::NativeConstruct();
	BackGroundBtn->OnClicked.AddDynamic(this, &UActionFinishedWidget::OnBackGroundBtnClicked);
}

void UActionFinishedWidget::NativeDestruct()
{
	BackGroundBtn->OnClicked.RemoveDynamic(this, &UActionFinishedWidget::OnBackGroundBtnClicked);
	Super::NativeDestruct();
}

void UActionFinishedWidget::OnBackGroundBtnClicked()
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
