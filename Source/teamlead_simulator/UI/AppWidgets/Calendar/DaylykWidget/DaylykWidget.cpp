// Fill out your copyright notice in the Description page of Project Settings.


#include "DaylykWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "teamlead_simulator/Core/Task/Task.h"
#include "teamlead_simulator/Core/TaskManager/TaskManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"
#include "teamlead_simulator/Core/TeammateManager/TeammateManager.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/Teammate/Teammate.h"
#include "teamlead_simulator/UI/ActionFinishedWidget/ActionFinishedWidget.h"
#include "teamlead_simulator/UI/AppWidgets/Calendar/DaylykTaskRowWidget/DaylykTaskRowWidget.h"
#include "teamlead_simulator/UI/AppWidgets/TaskManager/TableWidget/TableWidget.h"

UDaylykWidget::UDaylykWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UActionFinishedWidget> WBP_ActionFinished(
		TEXT("/Game/UI/WBP_ActionFinished")
	);
	if (WBP_ActionFinished.Succeeded())
		ActionFinishedWidgetClass = WBP_ActionFinished.Class;
	check(ActionFinishedWidgetClass)
}

void UDaylykWidget::NativeConstruct()
{
	Super::NativeConstruct();


	check(WBP_DaylykTaskRow1);
	check(WBP_DaylykTaskRow2);
	check(WBP_DaylykTaskRow3);
	check(WBP_DaylykTaskRow4);
	check(WBP_DaylykTaskRow5);
	
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	HUDWidget->BlockClickOnBackGroundBtn();

	ContinueBtn->OnClicked.AddDynamic(this, &UDaylykWidget::ContinueBtnClicked);

	WBP_DaylykTaskRow1->MainBtn->OnClicked.AddDynamic(this, &UDaylykWidget::Task1Selected);
	WBP_DaylykTaskRow2->MainBtn->OnClicked.AddDynamic(this, &UDaylykWidget::Task2Selected);
	WBP_DaylykTaskRow3->MainBtn->OnClicked.AddDynamic(this, &UDaylykWidget::Task3Selected);
	WBP_DaylykTaskRow4->MainBtn->OnClicked.AddDynamic(this, &UDaylykWidget::Task4Selected);
	WBP_DaylykTaskRow5->MainBtn->OnClicked.AddDynamic(this, &UDaylykWidget::Task5Selected);

	UTeammateManager* TeammateManager = GetGameInstance()->GetSubsystem<UTeammateManager>();
	checkf(TeammateManager, TEXT("No TeammateManager"));
	
	Teammates = TeammateManager->TeammatesArray;
	checkf(Teammates.Num() == 3, TEXT("Teammates.Num() != 3"));

	TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	checkf(TeamLead, TEXT("No teamlead"));

	TaskManager = GetGameInstance()->GetSubsystem<UTaskManager>();
	checkf(TaskManager, TEXT("No TaskManager"));

	ShowProgrammerReport(CurrentProgrammerIndex);
}

void UDaylykWidget::NativeDestruct()
{
	ContinueBtn->OnClicked.RemoveDynamic(this, &UDaylykWidget::ContinueBtnClicked);

	WBP_DaylykTaskRow1->MainBtn->OnClicked.RemoveDynamic(this, &UDaylykWidget::Task1Selected);
	WBP_DaylykTaskRow2->MainBtn->OnClicked.RemoveDynamic(this, &UDaylykWidget::Task2Selected);
	WBP_DaylykTaskRow3->MainBtn->OnClicked.RemoveDynamic(this, &UDaylykWidget::Task3Selected);
	WBP_DaylykTaskRow4->MainBtn->OnClicked.RemoveDynamic(this, &UDaylykWidget::Task4Selected);
	WBP_DaylykTaskRow5->MainBtn->OnClicked.RemoveDynamic(this, &UDaylykWidget::Task5Selected);
	
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	
	if (UTableWidget* TaskSectionWidget = HUDWidget->GetTaskManagerTasksSectionWidget())
		TaskSectionWidget->UpdateTable();
	
	HUDWidget->UnlockClickOnBackGroundBtn();
	
	ShowActionFinishedWidget();
	
	Super::NativeDestruct();
}

void UDaylykWidget::ContinueBtnClicked()
{
	if (IsCurrentProgrammerTeamLead)
	{
		RemoveFromParent();
		return;
	}

	ChooseTaskSizeBox->SetVisibility(ESlateVisibility::Visible);
	CurrentProgrammerIndex++;
	ShowProgrammerReport(CurrentProgrammerIndex);
}

void UDaylykWidget::Task1Selected()
{
	if (IsCurrentProgrammerTeamLead)
		TeamLead->TakeTask(BackLogNewTasks[0]);
	else
		CurrentTeammate->TakeTask(BackLogNewTasks[0]);
	
	ContinueBtnClicked();
}

void UDaylykWidget::Task2Selected()
{
	if (IsCurrentProgrammerTeamLead)
		TeamLead->TakeTask(BackLogNewTasks[1]);
	else
		CurrentTeammate->TakeTask(BackLogNewTasks[1]);
	
	ContinueBtnClicked();
}

void UDaylykWidget::Task3Selected()
{
	if (IsCurrentProgrammerTeamLead)
		TeamLead->TakeTask(BackLogNewTasks[2]);
	else
		CurrentTeammate->TakeTask(BackLogNewTasks[2]);
	
	ContinueBtnClicked();
}

void UDaylykWidget::Task4Selected()
{
	if (IsCurrentProgrammerTeamLead)
		TeamLead->TakeTask(BackLogNewTasks[3]);
	else
		CurrentTeammate->TakeTask(BackLogNewTasks[3]);
	
	ContinueBtnClicked();
}

void UDaylykWidget::Task5Selected()
{
	if (IsCurrentProgrammerTeamLead)
		TeamLead->TakeTask(BackLogNewTasks[4]);
	else
		CurrentTeammate->TakeTask(BackLogNewTasks[4]);
	
	ContinueBtnClicked();
}

void UDaylykWidget::ShowProgrammerReport(const int32 ProgrammerIndex)
{
	if (ProgrammerIndex > 2)
	{
		IsCurrentProgrammerTeamLead = true;
		SetProgrammerInfo(TeamLead->Avatar, TEXT("Вы"), {}, true);

		if (!TeamLead->IsAvailable())
		{
			ChooseTaskSizeBox->SetVisibility(ESlateVisibility::Hidden);
			SetRandomWorkOnTaskText(TeamLead->GetCurrentTask()->GetTaskName());
		}
		SetRandomTaskCompletedForTeamLead();
	}
	else
	{
		CurrentTeammate = Teammates[ProgrammerIndex];
		SetProgrammerInfo(CurrentTeammate->GetAvatar(), CurrentTeammate->GetTeammateName(), CurrentTeammate->GetSkills());
	
		if (!CurrentTeammate->IsAvailable())
		{
			ChooseTaskSizeBox->SetVisibility(ESlateVisibility::Hidden);
			SetRandomWorkOnTaskText(CurrentTeammate->GetCurrentTask()->GetTaskName());
		}
		SetRandomTaskCompletedForTeammate();
	}

	TArray TaskRows = {
		WBP_DaylykTaskRow1, WBP_DaylykTaskRow2, WBP_DaylykTaskRow3, WBP_DaylykTaskRow4, WBP_DaylykTaskRow5
	};
	
	for (UDaylykTaskRowWidget* Row : TaskRows)
	{
		check(Row);
		Row->SetVisibility(ESlateVisibility::Hidden);
	}

	BackLogNewTasks = TaskManager->GetTasksByStatus(ETaskStatus::New);

	const int32 TaskCount = BackLogNewTasks.Num();
	if (TaskCount == 0)
	{
		if (IsCurrentProgrammerTeamLead && TeamLead->IsAvailable()
			|| !IsCurrentProgrammerTeamLead && CurrentTeammate->IsAvailable())
			{
				WorkOnTaskText->SetText(FText::FromString(TEXT("Таски на спринт закончились.")));
			}
		
		ChooseTaskSizeBox->SetVisibility(ESlateVisibility::Hidden);
		return;
	}

	for (int32 i = 0; i < TaskRows.Num(); ++i)
	{
		if (i < TaskCount && BackLogNewTasks.IsValidIndex(i))
		{
			TaskRows[i]->SetVisibility(ESlateVisibility::Visible);
			TaskRows[i]->SetTaskNameText(BackLogNewTasks[i]);
		}
		else
		{
			TaskRows[i]->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}

void UDaylykWidget::SetProgrammerInfo(UTexture2D* Avatar, const FString& Name, const TArray<EProgrammerSkillName>& Skills,
	const bool IsTeamLead)
{
	if (Avatar)
	{
		FSlateBrush Brush;
		Brush.SetResourceObject(Avatar);
		Brush.ImageSize = FVector2D(64.f, 64.f);
		ProgrammerAvatarImg->SetBrush(Brush);
	}

	ProgrammerNameText->SetText(FText::FromString(Name));

	if (!IsTeamLead)
	{
		TArray<FString> SkillStrings;
		for (const EProgrammerSkillName& Skill : Skills)
		{
			FString SkillNameStr = StaticEnum<EProgrammerSkillName>()->
				GetDisplayNameTextByValue(static_cast<int64>(Skill)).ToString();
			SkillStrings.Add(FString::Printf(TEXT("%s"), *SkillNameStr));
		}

		const FString JoinedSkills = FString::Join(SkillStrings, TEXT(", "));
		ProgrammerSkillsText->SetText(FText::FromString(JoinedSkills));
	}
	else
	{
		ProgrammerSkillsText->SetText(FText::FromString("TeamLead"));
	}
}

void UDaylykWidget::SetRandomWorkOnTaskText(const FString& TaskName) const
{
	TArray<FString> WorkPhrases = {
		TEXT("Занимался с"),
		TEXT("Работал над"),
		TEXT("Трудился над"),
		TEXT("Разбирался с"),
		TEXT("Врубался в"),
		TEXT("Втыкал в"),
		TEXT("Копался в")
	};

	TArray<FString> EndPhrases = {
		TEXT("."),
		TEXT(", немного застрял, пытаюсь разобраться."),
		TEXT(", надеюсь, сегодня закончу.")
	};

	const int32 RandomStartIndex = UKismetMathLibrary::RandomIntegerInRange(0, WorkPhrases.Num() - 1);
	const int32 RandomEndIndex = UKismetMathLibrary::RandomIntegerInRange(0, EndPhrases.Num() - 1);
	const FString& WorkPhrase = WorkPhrases[RandomStartIndex];
	const FString& EndPhrase = EndPhrases[RandomEndIndex];
	const FString QuotedTaskName = FString::Printf(TEXT("«%s»"), *TaskName);
	const FString FinalText = FString::Printf(TEXT("%s %s%s"), *WorkPhrase, *QuotedTaskName, *EndPhrase);
	WorkOnTaskText->SetText(FText::FromString(FinalText));
}

void UDaylykWidget::SetRandomTaskCompletedForTeammate() const
{
	const TArray<FString> TaskCompletedPhrases = {
		TEXT("Готов к новым задачам! Что дальше?"),
		TEXT("Отлично справился — пора брать следующую!"),
		TEXT("Одна готова, продолжаем движение вперёд!"),
		TEXT("Задача выполнена! Есть что-то интересное на очереди?"),
		TEXT("Финишировал с прошлой, можно стартовать новую!"),
		
		TEXT("Закончил — и уже хочу в бой с новой задачей!"),
		TEXT("Ещё один шаг вперёд, продолжаем этот темп!"),
		TEXT("Готов к новым идеям и вызовам!"),
		TEXT("Задача завершена — движемся к новым вершинам!"),
		TEXT("Отлично поработали! Что берём дальше?")
	};

	const int32 RandomPhraseIndex = UKismetMathLibrary::RandomIntegerInRange(0, TaskCompletedPhrases.Num() - 1);
	const FString& FinalText = TaskCompletedPhrases[RandomPhraseIndex];
	TaskCompletedText->SetText(FText::FromString(FinalText));
}

void UDaylykWidget::SetRandomTaskCompletedForTeamLead() const
{
	const TArray<FString> TaskCompletedPhrases = {
		TEXT("Какая из этих задач станет моим новым бременем?"),
		TEXT("Ну что ж... что теперь на мою голову?"),
		TEXT("Закончил одно — пришло время страдать над следующим."),
		TEXT("Опять новая задачка? Я только начал отдыхать."),
		TEXT("Кажется, покой мне только снится. Что дальше?"),
		TEXT("Минус одна задача, плюс ещё один повод вздохнуть."),
		TEXT("Справился... но зачем? Всё равно будет новая."),
		TEXT("Закончил старое, обретаю новое — страдание."),
		TEXT("Что там дальше в списке вечных мучений?"),
		TEXT("Ещё одна задачка, ещё один шаг к бессмертной усталости.")
	};

	const int32 RandomPhraseIndex = UKismetMathLibrary::RandomIntegerInRange(0, TaskCompletedPhrases.Num() - 1);
	const FString& FinalText = TaskCompletedPhrases[RandomPhraseIndex];
	TaskCompletedText->SetText(FText::FromString(FinalText));
}

void UDaylykWidget::ShowActionFinishedWidget() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("Дейлик закончен, рабочий день начался!"))
		/*FText::FromString(TEXT("Теперь у всех есть задачи, аплодисменты мне!")),
		FText::FromString(TEXT("Задачи распределены... и снова в рабочий цикл.")),
		FText::FromString(TEXT("Дейлик окончен, теперь каждый знает, что делать (или делает вид).")),
		FText::FromString(TEXT("Список задач обновлён, теперь можно закрыть глаза на часок.")),
		FText::FromString(TEXT("Дейлик окончен, команда готова к новым подвигам… или к кофе.")),
		FText::FromString(TEXT("Все обсудили, теперь можно возвращаться к тайной практике прокрастинации.")),
		FText::FromString(TEXT("Дейлик окончен, каждый получил маленькую миссию великого масштаба.")),
		FText::FromString(TEXT("Дейлик завершён, теперь каждый знает, куда смотреть и кого винить.")),
		FText::FromString(TEXT("Все задачи услышаны, теперь можно начинать великие подвиги маленькими шагами.")),*/
	};

	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];

	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorGreen();
	ActionFinishedWgt->AddToViewport();
}
