// Fill out your copyright notice in the Description page of Project Settings.


#include "InterviewBtnWgt.h"

#include "Components/TextBlock.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"

void UInterviewBtnWgt::NativeConstruct()
{
	Super::NativeConstruct();

	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);
	TimeManager->OnDayOfWeekChanged.AddDynamic(this, &UInterviewBtnWgt::OnDayOfWeekChanged);

	CandidateNames = {
		TEXT("Александром Елисеевым"),
		TEXT("Ильёй Громовым"),
		TEXT("Дмитрием Коваленко"),
		TEXT("Максимом Лисицыным"),
		TEXT("Евгением Вороновым"),
		TEXT("Кириллом Агеевым"),
		TEXT("Фёдором Марковым"),
		TEXT("Арсением Павловым"),
		TEXT("Семёном Орловым"),
		TEXT("Ярославом Фадеевым"),
		
		TEXT("Анной Трофимовой"),
		TEXT("Дарьей Колесниковой"),
		TEXT("Екатериной Жуковой"),
		TEXT("Марией Романовской"),
		TEXT("Полиной Астафьевой"),
		TEXT("Викторией Лебедевой"),
		TEXT("Алиной Кузнецовой"),
		TEXT("Еленой Соловьёвой"),
		TEXT("Софией Власовой"),
		TEXT("Ксенией Бариновой")
	};

	UpdateInterviewName();
}

void UInterviewBtnWgt::NativeDestruct()
{
	if (TimeManager)
		TimeManager->OnDayOfWeekChanged.RemoveDynamic(this, &UInterviewBtnWgt::OnDayOfWeekChanged);
	
	Super::NativeDestruct();
}

void UInterviewBtnWgt::OnDayOfWeekChanged()
{
	UpdateInterviewName();
}

void UInterviewBtnWgt::UpdateInterviewName()
{
	if (!EventNameText)
		return;

	if (CandidateNames.Num() == 0)
	{
		EventNameText->SetText(FText::FromString(TEXT("Собеседование")));
		return;
	}

	// Выбираем случайное имя
	const int32 Index = FMath::RandRange(0, CandidateNames.Num() - 1);
	const FString SelectedName = CandidateNames[Index];

	// Устанавливаем текст
	EventNameText->SetText(FText::FromString(
		FString::Printf(TEXT("Собеседование с %s"), *SelectedName)
	));
}
