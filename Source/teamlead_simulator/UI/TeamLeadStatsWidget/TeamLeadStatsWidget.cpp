// Fill out your copyright notice in the Description page of Project Settings.


#include "TeamLeadStatsWidget.h"

#include "Components/TextBlock.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"

void UTeamLeadStatsWidget::NativeConstruct()
{
	Super::NativeConstruct();

	StatsSubsystem = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	if (StatsSubsystem)
	{
		// Подписка на делегат
		StatsSubsystem->OnStatsChanged.AddDynamic(this, &UTeamLeadStatsWidget::UpdateStats);

		// Обновить UI один раз при создании
		UpdateStats();
	}
}

void UTeamLeadStatsWidget::NativeDestruct()
{
	if (StatsSubsystem)
	{
		// Отписка
		StatsSubsystem->OnStatsChanged.RemoveDynamic(this, &UTeamLeadStatsWidget::UpdateStats);
	}
	
	Super::NativeDestruct();
}

void UTeamLeadStatsWidget::UpdateStats()
{
	if (!StatsSubsystem)
		return;

	// Обновляем текст
	HealthStatusText->SetText(StatsSubsystem->GetHealthStatus());
	BurnoutStatusText->SetText(StatsSubsystem->GetBurnoutStatus());
	CompanyStatusStatusText->SetText(StatsSubsystem->GetCompanyStatus());
	ProductivityStatusText->SetText(StatsSubsystem->GetProductivityStatus());

	// Обновляем цвет
	HealthStatusText->SetColorAndOpacity(GetColorForValue(StatsSubsystem->GetHealthAsNumber()));
	BurnoutStatusText->SetColorAndOpacity(GetColorForValue(StatsSubsystem->GetBurnoutAsNumber(), true));
	CompanyStatusStatusText->SetColorAndOpacity(GetColorForValue(StatsSubsystem->GetCompanyStatusAsNumber()));
	ProductivityStatusText->SetColorAndOpacity(GetColorForValue(StatsSubsystem->GetProductivityAsNumber()));
}

FSlateColor UTeamLeadStatsWidget::GetColorForValue(float Value, const bool bInvert) const
{
	if (bInvert)
	{
		Value = 100.f - Value; // инвертируем шкалу (для выгорания) P.S. Делать её инвертированной было ошибкой.
	}

	if (Value > 80.f) return FSlateColor(FLinearColor(FColor::FromHex(TEXT("#08cf65"))));
	if (Value > 60.f) return FSlateColor(FLinearColor(FColor::FromHex(TEXT("#5a7d3f"))));
	if (Value > 40.f) return FSlateColor(FLinearColor(FColor::FromHex(TEXT("#736433"))));
	if (Value > 20.f) return FSlateColor(FLinearColor(FColor::FromHex(TEXT("#83542b"))));
	if (Value > 0.f)  return FSlateColor(FLinearColor(FColor::FromHex(TEXT("#c5120d"))));
	return FSlateColor(FLinearColor::Red);
}
