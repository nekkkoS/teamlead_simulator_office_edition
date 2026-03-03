// Fill out your copyright notice in the Description page of Project Settings.


#include "WeekendReminderWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/TaskManager/TaskManager.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UWeekendReminderWidget::NativeConstruct()
{
	Super::NativeConstruct();

	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager)
	if (TimeManager)
	{
		TimeManager->OnDayOfWeekChanged.AddDynamic(this, &UWeekendReminderWidget::UpdateWeekDayReminderText);
		TimeManager->OnDayOfWeekChanged.AddDynamic(this, &UWeekendReminderWidget::UpdateDeadlineReminderText);
		TimeManager->OnDayOfWeekChanged.AddDynamic(this, &UWeekendReminderWidget::UpdateTasksReminderText);
		UpdateWeekDayReminderText();
		UpdateDeadlineReminderText();
		UpdateTasksReminderText();
	}

	if (RestUntilMondayBtn && ThinkAgainBtn)
	{
		RestUntilMondayBtn->OnClicked.AddDynamic(this, &UWeekendReminderWidget::OnRestUntilMondayBtnClicked);
		ThinkAgainBtn->OnClicked.AddDynamic(this, &UWeekendReminderWidget::OnThinkAgainBtnClicked);
	}
}

void UWeekendReminderWidget::NativeDestruct()
{
	if (TimeManager)
	{
		TimeManager->OnDayOfWeekChanged.RemoveDynamic(this, &UWeekendReminderWidget::UpdateWeekDayReminderText);
		TimeManager->OnDayOfWeekChanged.RemoveDynamic(this, &UWeekendReminderWidget::UpdateDeadlineReminderText);
		TimeManager->OnDayOfWeekChanged.RemoveDynamic(this, &UWeekendReminderWidget::UpdateTasksReminderText);
	}

	if (RestUntilMondayBtn && ThinkAgainBtn)
	{
		RestUntilMondayBtn->OnClicked.RemoveDynamic(this, &UWeekendReminderWidget::OnRestUntilMondayBtnClicked);
		ThinkAgainBtn->OnClicked.RemoveDynamic(this, &UWeekendReminderWidget::OnThinkAgainBtnClicked);
	}
	
	Super::NativeDestruct();
}

void UWeekendReminderWidget::UpdateWeekDayReminderText()
{
	if (!WeekDayReminderText || !TimeManager) return;

	static const TMap<EGameDayOfWeek, TArray<FString>> WeekendPhrases = 
	{
		// --------- СУББОТА ---------
		{
			EGameDayOfWeek::Saturday,
			{
				TEXT("Суббота! Можно наконец-то делать ничего профессионально."),
				TEXT("Суббота: планов много, сделано будет почти ничего."),
				TEXT("Наступила суббота. Время отдыха… или бытовых квестов."),
				TEXT("Суббота — лучший день недели. Никакой работы, только расслабон."),
				TEXT("Суббота: единственный день, когда будильник — враг народа."),
				TEXT("Суббота! Время выдохнуть и забыть, что такое дедлайны."),
				TEXT("Суббота: можно поспать, поесть и снова поспать. Идеальный цикл.")
				}
			},

		// --------- ВОСКРЕСЕНЬЕ ---------
		{
			EGameDayOfWeek::Sunday,
			{
				TEXT("Воскресенье — день спокойствия… и лёгкой тревоги перед понедельником."),
				TEXT("Сегодня воскресенье. Последний кусочек свободы."),
				TEXT("Воскресенье: отдыхаем, пока можно. Завтра — новое испытание."),
				TEXT("Воскресенье — день, когда делается «ничего» и ещё немного «ничего»."),
				TEXT("Сегодня воскресенье. Время беречь нервы перед рабочей неделей."),
				TEXT("Воскресенье: день тишины, ленивых мыслей и моральной подготовки."),
				}
			}
	};

	const EGameDayOfWeek CurrentDay = TimeManager->GetCurrentDayOfWeek();

	const TArray<FString>* Phrases = WeekendPhrases.Find(CurrentDay);
	if (!Phrases)
	{
		WeekDayReminderText->SetText(FText::FromString(TEXT("???")));
		return;
	}

	// Выбираем рандомную фразу
	const int32 Index = FMath::RandRange(0, Phrases->Num() - 1);

	WeekDayReminderText->SetText(FText::FromString((*Phrases)[Index]));
}

void UWeekendReminderWidget::UpdateDeadlineReminderText()
{
	if (!TimeManager || !DeadlineReminderText)
		return;

	const int32 DaysBeforeDeadline = TimeManager->GetDaysBeforeDeadline();

	const FString ResultText = FString::Printf(
		TEXT("До дедлайна %d %s."),
		DaysBeforeDeadline,
		// Простое склонение слова "день"
		(DaysBeforeDeadline % 10 == 1 && DaysBeforeDeadline % 100 != 11) ? TEXT("день") :
		(DaysBeforeDeadline % 10 >= 2 && DaysBeforeDeadline % 10 <= 4 &&
		 (DaysBeforeDeadline % 100 < 10 || DaysBeforeDeadline % 100 >= 20)) ? TEXT("дня") :
		TEXT("дней")
	);

	DeadlineReminderText->SetText(FText::FromString(ResultText));
}

void UWeekendReminderWidget::UpdateTasksReminderText()
{
	if (!TasksReminderText)
		return;

	auto* TaskManager = GetGameInstance()->GetSubsystem<UTaskManager>();
	if (!TaskManager)
		return;

	const int32 TasksInBacklog =
		TaskManager->GetAllTasks().Num() -
		TaskManager->GetTasksByStatus(ETaskStatus::InProduction).Num();

	const FString ResultText = FString::Printf(
		TEXT("В беклоге %d %s."),
		TasksInBacklog,
		// Простое склонение слова "задача"
		(TasksInBacklog % 10 == 1 && TasksInBacklog % 100 != 11) ? TEXT("задача") :
		(TasksInBacklog % 10 >= 2 && TasksInBacklog % 10 <= 4 &&
		 (TasksInBacklog % 100 < 10 || TasksInBacklog % 100 >= 20)) ? TEXT("задачи") :
		TEXT("задач")
	);

	TasksReminderText->SetText(FText::FromString(ResultText));
}

void UWeekendReminderWidget::OnRestUntilMondayBtnClicked()
{
	auto* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	check(TeamLead);
	if (TeamLead)
	{
		TeamLead->SetAmIWorking(false);
		TeamLead->SetDoWorkOnWeekend(false);
	}

	SetVisibility(ESlateVisibility::Collapsed);
	BlurOffAndAllowClickOnBackGroundBtn();
	TimeManager->AdvanceToNextWorkDay();
	ShowHUDNewDayReminderAndBlurOn();
}

void UWeekendReminderWidget::OnThinkAgainBtnClicked()
{
	SetVisibility(ESlateVisibility::Collapsed);
	BlurOffAndAllowClickOnBackGroundBtn();

	auto* TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	check(TeamLead);
	TeamLead->SetDoWorkOnWeekend(true);
	TeamLead->SetAmIWorking(true);
}

void UWeekendReminderWidget::BlurOffAndAllowClickOnBackGroundBtn()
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
	HUDWidget->UnlockClickOnBackGroundBtn();
}

void UWeekendReminderWidget::ShowHUDNewDayReminderAndBlurOn() const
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

	HUDWidget->ShowNewDayReminder();
	HUDWidget->BlurOn();
}
