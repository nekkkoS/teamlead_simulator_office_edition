// Fill out your copyright notice in the Description page of Project Settings.


#include "WorkDayReminderWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "teamlead_simulator/Core/TaskManager/TaskManager.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"

void UWorkDayReminderWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (CloseBtn)
		CloseBtn->OnClicked.AddDynamic(this, &UWorkDayReminderWidget::OnCloseBtnClicked);

	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager)
	if (TimeManager)
	{
		TimeManager->OnDayOfWeekChanged.AddDynamic(this, &UWorkDayReminderWidget::UpdateWeekDayReminderText);
		TimeManager->OnDayOfWeekChanged.AddDynamic(this, &UWorkDayReminderWidget::UpdateDeadlineReminderText);
		TimeManager->OnDayOfWeekChanged.AddDynamic(this, &UWorkDayReminderWidget::UpdateTasksReminderText);
		UpdateWeekDayReminderText();
		UpdateDeadlineReminderText();
		UpdateTasksReminderText();
	}
}

void UWorkDayReminderWidget::NativeDestruct()
{
	if (CloseBtn)
		CloseBtn->OnClicked.RemoveDynamic(this, &UWorkDayReminderWidget::OnCloseBtnClicked);
	
	if (TimeManager)
	{
		TimeManager->OnDayOfWeekChanged.RemoveDynamic(this, &UWorkDayReminderWidget::UpdateWeekDayReminderText);
		TimeManager->OnDayOfWeekChanged.RemoveDynamic(this, &UWorkDayReminderWidget::UpdateDeadlineReminderText);
		TimeManager->OnDayOfWeekChanged.RemoveDynamic(this, &UWorkDayReminderWidget::UpdateTasksReminderText);
	}
	
	Super::NativeDestruct();
}

void UWorkDayReminderWidget::OnCloseBtnClicked()
{
	BlurOffAndUnlockClickOnBackGroundBtn();
	SetVisibility(ESlateVisibility::Collapsed);
}

void UWorkDayReminderWidget::BlurOffAndUnlockClickOnBackGroundBtn() const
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

void UWorkDayReminderWidget::UpdateWeekDayReminderText()
{
	if (!WeekDayReminderText || !TimeManager)
		return;
	
	static const TMap<EGameDayOfWeek, TArray<FString>> PhrasesByDay = {

	// ---------------- ПОНЕДЕЛЬНИК ----------------
	{
		EGameDayOfWeek::Monday,
		{
			TEXT("Снова понедельник… держимся, как можем."),
			TEXT("Понедельник: день, когда кофе — не напиток, а спасение."),
			TEXT("Ну здравствуй, понедельник. Никто не ждал, а ты пришёл."),
			TEXT("Если ты это читаешь, значит ты пережил выходные. Поздравляю."),
			TEXT("Понедельник: сегодня мы снова делаем вид, что нам не больно."),
			TEXT("Наступил понедельник. Всем оставаться на своих местах!"),
			TEXT("Каждый понедельник — это DLC к выгоранию."),
			TEXT("Понедельник. Просто понедельник. Без комментариев.")
			}
		},

	// ---------------- ВТОРНИК ----------------
	{
		EGameDayOfWeek::Tuesday,
		{
			TEXT("Вторник: та самая стадия, когда начинаешь что-то понимать."),
			TEXT("Сегодня вторник — настроение: живу, потому что надо."),
			TEXT("Вторник: ещё рано выгорать, но уже хочется."),
			TEXT("Наступил вторник. Кажется, работа действительно началась."),
			TEXT("Вторник — день, когда энергии чуть больше, чем в понедельник. Чуть-чуть."),
			TEXT("Вторник: уже не так больно, но всё ещё сомнительно."),
			TEXT("Вторник: работаем, потому что пятница пока далеко.")
			}
		},

	// ---------------- СРЕДА ----------------
	{
		EGameDayOfWeek::Wednesday,
		{
			TEXT("Среда — экватор выгорания. Держимся."),
			TEXT("Сегодня среда — половину недели пережили, половина впереди."),
			TEXT("Среда: уже слишком поздно бросать работу, но ещё рано радоваться."),
			TEXT("Среда — идеальный день, чтобы задуматься: «А зачем всё это?»"),
			TEXT("Среда — день, когда начинаешь верить в пятницу."),
			TEXT("Среда. Вдох — выдох. Мы почти победили."),
			}
		},

	// ---------------- ЧЕТВЕРГ ----------------
	{
		EGameDayOfWeek::Thursday,
		{
			TEXT("Четверг — почти пятница. Но не пятница. Увы."),
			TEXT("Сегодня четверг. Держимся из последних сил."),
			TEXT("Четверг — то самое странное чувство: вроде конец близко, но нет."),
			}
		},

	// ---------------- ПЯТНИЦА ----------------
	{
		EGameDayOfWeek::Friday,
		{
			TEXT("Пятница! Живём одной надеждой — дожить до вечера."),
			TEXT("Сегодня пятница — день великих планов и малой продуктивности."),
			TEXT("Сегодня пятница. Эмоциональное состояние: почти свободен."),
			TEXT("Пятница: кофе становится вкуснее, задачи — легче, жизнь — ярче."),
			TEXT("Пятница. Если что — всё после выходных."),
			TEXT("Пятница — лучший день недели. Спорить бессмысленно.")
			}
		}
	};

	const EGameDayOfWeek CurrentDay = TimeManager->GetCurrentDayOfWeek();
	// Достаём список фраз для текущего дня
	const TArray<FString>* PhrasesPtr = PhrasesByDay.Find(CurrentDay);

	FString FinalText = TEXT("???");

	if (PhrasesPtr && PhrasesPtr->Num() > 0)
	{
		const int32 RandomIndex = FMath::RandRange(0, PhrasesPtr->Num() - 1);
		FinalText = (*PhrasesPtr)[RandomIndex];
	}

	WeekDayReminderText->SetText(FText::FromString(FinalText));
}

void UWorkDayReminderWidget::UpdateDeadlineReminderText()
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

void UWorkDayReminderWidget::UpdateTasksReminderText()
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
