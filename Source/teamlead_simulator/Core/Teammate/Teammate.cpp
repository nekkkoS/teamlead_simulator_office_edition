// Fill out your copyright notice in the Description page of Project Settings.


#include "Teammate.h"

#include "teamlead_simulator/Core/ProductionSubsystem/ProductionSubsystem.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"

void UTeammate::Init(const FTeammateInitData& InitData)
{
	TimeManager = GetWorld()->GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);
	TimeManager->OnTimeChanged.AddDynamic(this, &UTeammate::OnTimeChanged);

	ProductionSubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UProductionSubsystem>();
	check(ProductionSubsystem);
	
	Name = InitData.Name;
	NameInTvoritPadezh = InitData.NameInTvoritPadezh;
	SkillsArray = InitData.Skills;
	Avatar = InitData.Avatar;

	switch (InitData.ProgrammerLevel)
	{
	case EProgrammerLevel::Junior:
		SkillLevel = 0.2f;
		break;
	case EProgrammerLevel::Middle:
		SkillLevel = 0.4f;
		break;
	case EProgrammerLevel::Senior:
		SkillLevel = 0.7f;
		break;
	case EProgrammerLevel::Dmitriy:
		SkillLevel = 1.0f;
		break;
	}
}

void UTeammate::UpdateData(const FTeammateInitData& NewData)
{
	Name = NewData.Name;
	NameInTvoritPadezh = NewData.NameInTvoritPadezh;
	SkillsArray = NewData.Skills;
	Avatar = NewData.Avatar;

	switch (NewData.ProgrammerLevel)
	{
	case EProgrammerLevel::Junior:
		SkillLevel = 0.2f;
		break;
	case EProgrammerLevel::Middle:
		SkillLevel = 0.4f;
		break;
	case EProgrammerLevel::Senior:
		SkillLevel = 0.7f;
		break;
	case EProgrammerLevel::Dmitriy:
		SkillLevel = 1.0f;
		break;
	}
}

void UTeammate::TakeTask(UTask* Task)
{
	if (!Task)
		return;

	if (Task->GetStatus() == ETaskStatus::New)
	{
		const int32 MissingSkillsCount = CalculateMissingSkillsPenalty(Task);
		const float Multiplier = 1.0f + MissingSkillsCount * 0.2f;
		const float HoursForAdd = Task->GetEstimatedHours() * (Multiplier - 1.0f);
		Task->IncreaseAdditionalHours(FMath::RoundToInt(HoursForAdd));
		Task->IncreaseRemainingHours(HoursForAdd);
	}
	TaskArray.Add(Task);
	CurrentTask = TaskArray[0];
	Task->AssigneeTo(this);
	CurrentTask->SetStatus(ETaskStatus::InDevelopment);
	check(CurrentTask->GetStatus() == ETaskStatus::InDevelopment);
}

void UTeammate::BeginDestroy()
{
	if (TimeManager)
		TimeManager->OnTimeChanged.RemoveDynamic(this, &UTeammate::OnTimeChanged);
	
	UObject::BeginDestroy();
}

void UTeammate::AskHelpInChat() const
{
	check(Avatar != nullptr);
	check(CurrentTask != nullptr);

	// --- Приветствие ---
	const TArray<FString> Greetings = {
		TEXT("Привет!"),
		TEXT("Прив!"),
		TEXT("Хай!"),
		TEXT("Даров!"),
		TEXT("Здоровеньки булы!")
	};

	int32 GreetingIndex = FMath::RandRange(0, Greetings.Num() - 1);
	static TMap<const UTeammate*, int32> LastGreetingIndices;
	int32* LastGreetingIndexPtr = LastGreetingIndices.Find(this);

	if (LastGreetingIndexPtr && *LastGreetingIndexPtr == GreetingIndex && Greetings.Num() > 1)
		GreetingIndex = (GreetingIndex + 1) % Greetings.Num();

	LastGreetingIndices.Add(this, GreetingIndex);

	const int32 CurrentGameHour = TimeManager->GetCurrentHour();
	const FString CurrentGameDayOfWeek = TimeManager->GetDayOfWeekString();
	const FText FormattedMessageTime = FText::FromString(FString::Printf(TEXT("%02d:00, %s"), CurrentGameHour,
		*CurrentGameDayOfWeek));
	
	const FText GreetingMessage = FText::FromString(Greetings[GreetingIndex]);

	const FText SenderName = FText::FromString(Name);
	OnTeammateMessageSent.Broadcast(Avatar, SenderName, FormattedMessageTime, GreetingMessage);

	
	// --- Просьба о помощи ---
	const FString TaskName = CurrentTask ? CurrentTask->GetTaskName() : TEXT("___имя_таски___");

	const TArray<FString> HelpMessages = {
		TEXT("Я что-то совсем не в ладах с {task_name}, поможешь?"),
		TEXT("Не могу разобраться с {task_name} :( Можешь помочь?"),
		TEXT("Что-то я совсем не в кондициях на {task_name}... Подсобишь?"),
		TEXT("{task_name} оказалась мне не по силам, поможешь?"),
		TEXT("Можем созвониться по {task_name}? Не могу разобрать одну проблему.")
	};

	int32 HelpIndex = FMath::RandRange(0, HelpMessages.Num() - 1);
	static TMap<const UTeammate*, int32> LastHelpIndices;
	int32* LastHelpIndexPtr = LastHelpIndices.Find(this);

	if (LastHelpIndexPtr && *LastHelpIndexPtr == HelpIndex && HelpMessages.Num() > 1)
		HelpIndex = (HelpIndex + 1) % HelpMessages.Num();

	LastHelpIndices.Add(this, HelpIndex);

	FString FinalMessage = HelpMessages[HelpIndex];
	FinalMessage.ReplaceInline(TEXT("{task_name}"),
		*FString::Printf(TEXT("\"%s\""), *TaskName));
	
	const FText Message = FText::FromString(FinalMessage);
	OnTeammateMessageSent.Broadcast(Avatar, SenderName, FormattedMessageTime, Message);
}

void UTeammate::SendDecidedItMyselfMsgInChat() const
{
	check(Avatar != nullptr);
	const FText SenderName = FText::FromString(Name);

	const TArray<FString> FiguredOutMessages = {
		TEXT("Починилось!"),
		TEXT("Всё, решилось, сорян за беспокойство"),
		TEXT("Ух, всё, допёрлось само)"),
		TEXT("Ага, понятно в чём проблема — не отвлекаю"),
		TEXT("Осилилось само вроде, если что — ещё напишу")
	};

	int32 Index = FMath::RandRange(0, FiguredOutMessages.Num() - 1);
	static TMap<const UTeammate*, int32> LastFiguredOutIndices;
	int32* LastIndexPtr = LastFiguredOutIndices.Find(this);

	if (LastIndexPtr && *LastIndexPtr == Index && FiguredOutMessages.Num() > 1)
		Index = (Index + 1) % FiguredOutMessages.Num();

	LastFiguredOutIndices.Add(this, Index);

	const int32 CurrentGameHour = TimeManager->GetCurrentHour();
	const FString CurrentGameDayOfWeek = TimeManager->GetDayOfWeekString();
	const FText FormattedMessageTime = FText::FromString(FString::Printf(TEXT("%02d:00, %s"), CurrentGameHour,
		*CurrentGameDayOfWeek));
	
	const FText Message = FText::FromString(FiguredOutMessages[Index]);
	OnTeammateMessageSent.Broadcast(Avatar, SenderName, FormattedMessageTime, Message);
}

void UTeammate::OnTimeChanged()
{
	if (!TimeManager->IsWeekend() && TimeManager->IsWorkTime())
		WorkOnTask();
}

void UTeammate::WorkOnTask()
{
	if (!CurrentTask)
	{
		if (!TaskArray.IsEmpty())
		{
			CurrentTask = TaskArray[0];
			// TODO: Я не понимаю как сюда может приходить таска со статусом New, но факт в том, что это происходит
			// "Как же так? Обидно. Буду ли фиксить? Нет."
			CurrentTask->SetStatus(ETaskStatus::InDevelopment);
		}
		else
			return;
	}
	
	check(CurrentTask->GetStatus() == ETaskStatus::InDevelopment || CurrentTask->GetStatus() == ETaskStatus::InProduction);
	
	if (CurrentTask->GetDeveloperStuckHours() == 0)
	{
		const float ChanceToGetStuck = (1.f - SkillLevel) * 0.3f;
		// Пытаемся застрять (если ещё не застревал)
		if (!CurrentTask->GetHasAlreadyStuckOnce() && FMath::FRand() < ChanceToGetStuck)
		{
			CurrentTask->SetDeveloperStuckHours(6);
			CurrentTask->SetHasAlreadyStuckOnce();
			AskHelpInChat();
			
			CurrentTask->IncrementTimeSpentHours();
			return;
		}

		// Нормальная работа
		CurrentTask->IncrementTimeSpentHours();
		CurrentTask->DecrementRemainingHours();
	
		float BugChance = (1.0f - SkillLevel) * 0.5f;
		if (FMath::FRand() < BugChance)
			CurrentTask->IncrementUndiscoveredBugsCount();

		// Проверка завершения задачи
		if (CurrentTask->GetRemainingHours() <= 0)
		{
			// Если таска возвращена с тестирования, она минует ревью лида и систему тестирования
			if (CurrentTask->GetIsReturnedFromTesting())
				ProductionSubsystem->SendTaskToProduction(CurrentTask);
			else
				CurrentTask->SubmitForReview();
			
			CurrentTask = nullptr;
			TaskArray.RemoveAt(0);
		}
	}
	else  // если застрял
	{
		CurrentTask->IncrementTimeSpentHours();
		CurrentTask->DecrementDeveloperStuckHours();
		if (CurrentTask->GetDeveloperStuckHours() == 0)
		{
			SendDecidedItMyselfMsgInChat();
		}
	}
}

int32 UTeammate::CalculateMissingSkillsPenalty(const UTask* Task) const
{
	int32 MissingCount = 0;
	for (EProgrammerSkillName Required : Task->RequiredSkills)
	{
		if (!SkillsArray.Contains(Required))
			MissingCount += 2;
	}

	return MissingCount;
}

