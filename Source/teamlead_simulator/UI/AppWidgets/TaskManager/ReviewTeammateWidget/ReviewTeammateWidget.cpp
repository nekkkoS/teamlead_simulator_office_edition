// Fill out your copyright notice in the Description page of Project Settings.


#include "ReviewTeammateWidget.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "teamlead_simulator/Core/QASubsystem/QASubsystem.h"
#include "teamlead_simulator/Core/TaskManager/TaskManager.h"
#include "teamlead_simulator/Core/TeamLeadSubsystem/TeamLeadSubsystem.h"
#include "teamlead_simulator/Core/TimeManager/TimeManager.h"
#include "teamlead_simulator/Core/TLSimHUD/TLSimHUD.h"
#include "teamlead_simulator/UI/ActionFinishedWidget/ActionFinishedWidget.h"
#include "teamlead_simulator/UI/AppWidgets/TaskManager/InboxCardWidget/InboxCardWidget.h"
#include "teamlead_simulator/UI/HUD/TLSimHUDWidget.h"
#include "teamlead_simulator/UI/HUD/OpenTaskManagerWidget/OpenTaskManagerWidget.h"

void UReviewTeammateWidget::Init(UTask* Task, UInboxCardWidget* OwnerInboxCardWidget)
{
	check(Task != nullptr);
	check(OwnerInboxCardWidget != nullptr);
	TaskForThisWidget = Task;
	OwnerWidget = OwnerInboxCardWidget;
}

UReviewTeammateWidget::UReviewTeammateWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	static ConstructorHelpers::FClassFinder<UActionFinishedWidget> WBP_ActionFinished(
		TEXT("/Game/UI/WBP_ActionFinished")
	);
	if (WBP_ActionFinished.Succeeded())
		ActionFinishedWidgetClass = WBP_ActionFinished.Class;
	check(ActionFinishedWidgetClass)
}

void UReviewTeammateWidget::NativeConstruct()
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

	SendToQAWithoutLookingBtn->OnClicked.AddDynamic(this, &UReviewTeammateWidget::SendToQAWithoutLooking);
	LookAtCodeBtn->OnClicked.AddDynamic(this, &UReviewTeammateWidget::LookAtCode);
	HUDWidget->OnBackgroundBtnClicked.AddDynamic(this, &UReviewTeammateWidget::HandleBackgroundBtnClickedFromHUD);

	TeamLead = GetGameInstance()->GetSubsystem<UTeamLeadSubsystem>();
	check(TeamLead);

	TimeManager = GetGameInstance()->GetSubsystem<UTimeManager>();
	check(TimeManager);

	QASubsystem = GetGameInstance()->GetSubsystem<UQASubsystem>();
	check(QASubsystem);

	TaskManager = GetGameInstance()->GetSubsystem<UTaskManager>();
	check(TaskManager);
}

void UReviewTeammateWidget::NativeDestruct()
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

	SendToQAWithoutLookingBtn->OnClicked.RemoveDynamic(this, &UReviewTeammateWidget::SendToQAWithoutLooking);
	LookAtCodeBtn->OnClicked.RemoveDynamic(this, &UReviewTeammateWidget::LookAtCode);
	HUDWidget->OnBackgroundBtnClicked.RemoveDynamic(this, &UReviewTeammateWidget::HandleBackgroundBtnClickedFromHUD);
	
	Super::NativeDestruct();
}

void UReviewTeammateWidget::SendToQAWithoutLooking()
{
	check(TaskForThisWidget != nullptr);
	TeamLead->SendToQATeammateTaskWithoutLooking(TaskForThisWidget);
	if (OwnerWidget)
		OwnerWidget->RemoveFromParent();
	
	ShowActionFinishedWidgetWithoutLooking();

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	const TArray<UTask*> TasksForReview = TaskManager->GetTasksByStatus(ETaskStatus::InReview);
	if (TasksForReview.Num() <= 0)
		HUDWidget->WBP_OpenTaskManager->SetReminderVisible(false);
	
	RemoveFromParent();
}

void UReviewTeammateWidget::LookAtCode()
{
	check(TaskForThisWidget != nullptr);
	if (TeamLead->ReviewTask(TaskForThisWidget))
	{
		TeamLead->ReturnToDeveloper(TaskForThisWidget);
		ShowActionFinishedTeamLeadFoundBugs();
	}
	else
	{
		if (QASubsystem)
			QASubsystem->SubmitTaskForTesting(TaskForThisWidget);
		
		ShowActionFinishedTeamLeadApproved();
	}

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC)
		return;

	ATLSimHUD* HUD = Cast<ATLSimHUD>(PC->GetHUD());
	if (!HUD)
		return;

	UTLSimHUDWidget* HUDWidget = HUD->GetHUDWidget();
	if (!HUDWidget)
		return;

	const TArray<UTask*> TasksForReview = TaskManager->GetTasksByStatus(ETaskStatus::InReview);
	if (TasksForReview.Num() <= 0)
		HUDWidget->WBP_OpenTaskManager->SetReminderVisible(false);
	
	TimeManager->AdvanceTime(1);
	
	RemoveFromParent();
}

void UReviewTeammateWidget::HandleBackgroundBtnClickedFromHUD()
{
	RemoveFromParent();
}

void UReviewTeammateWidget::ShowActionFinishedWidgetWithoutLooking() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("Вы доверяете команде и передаёте в тестирование не глядя.")),
		/*FText::FromString(TEXT("Тимлид верит в программиста и не тратит драгоценное время на проверку задачи.")),
		FText::FromString(TEXT("Вы доверяете процессу: баги пусть сами себя находят.")),
		FText::FromString(TEXT("Вы отдали задачу на тестирование, не проверив, и верите, что баги не вырвутся наружу."))*/
	};
	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];
	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorYellow();
	ActionFinishedWgt->AddToViewport();
}

void UReviewTeammateWidget::ShowActionFinishedTeamLeadFoundBugs() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("Тимлид нашёл баги, задача возвращается на доработку.")),
		FText::FromString(TEXT("Тщательно прошерстив код, вы обнаружили в нём несколько спорных моментов, которые могут плохо закончиться. Задача возвращается обратно разработчику.")),
		FText::FromString(TEXT("Баги найдены! Разработчику придётся поработать ещё немного.")),
		FText::FromString(TEXT("Тимлид досконально проверил код и отправил задачу обратно с пометкой 'исправить'.")),
		FText::FromString(TEXT("Тщательная инспекция выявила недочёты. Разработчик, готовьтесь к исправлениям!")),
		FText::FromString(TEXT("После проверки стало ясно: здесь ещё есть что улучшать. Задача возвращена.")),
		FText::FromString(TEXT("Задача не прошла ваш фильтр строгости: возвращаем на доработку.")),
		FText::FromString(TEXT("Вы обнаружили баги, которые QA могли бы найти... но лучше, чтобы разработчик исправил уже сейчас.")),
		FText::FromString(TEXT("Некоторые моменты в коде вызывают вопросы... возвращаем задачу разработчику.")),
	};
	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];
	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorRed();
	ActionFinishedWgt->AddToViewport();
}

void UReviewTeammateWidget::ShowActionFinishedTeamLeadApproved() const
{
	UActionFinishedWidget* ActionFinishedWgt = CreateWidget<UActionFinishedWidget>(
		GetWorld(), ActionFinishedWidgetClass);
	if (!ActionFinishedWgt)
	{
		UE_LOG(LogTemp, Error, TEXT("ActionFinishedWgt was not create"));
		return;
	}

	TArray<FText> ActionFinishedTexts = {
		FText::FromString(TEXT("Выглядит неплохо, таска отправляется на тестирование.")),
		FText::FromString(TEXT("Долго щурясь и всматриваясь в код, вы всё-же не смогли найти к чему придраться. Задача отправляется на тестирование.")),
		FText::FromString(TEXT("Ваша внимательность не обнаружила проблем. Задача готова к тестированию.")),
		FText::FromString(TEXT("После тщательной проверки вы не нашли багов. Пусть QA оценит работу.")),
		FText::FromString(TEXT("Тимлид удовлетворён — задача отправляется в руки тестировщиков.")),
		FText::FromString(TEXT("Критических замечаний нет, задача идёт к QA.")),
		FText::FromString(TEXT("Ревью завершено, багов нет — задача готова к тестированию.")),
		FText::FromString(TEXT("После нескольких глубоких вдохов и анализа вы разрешаете задаче отправиться в тестирование.")),
		FText::FromString(TEXT("Тимлид проверил и одобрил — задача идёт к QA.")),
		FText::FromString(TEXT("Всё выглядит аккуратно, тестировщики, готовьтесь принять эстафету.")),
		FText::FromString(TEXT("Задача прошла фильтр критического взгляда. Пусть QA её проверит.")),
		FText::FromString(TEXT("Тимлид одобрил код, QA, держитесь, всё зависит от вас теперь!")),
		FText::FromString(TEXT("Вы просмотрели всё и решили: да, теперь можно и тестировщикам отдавать.")),
	};
	const int32 RandomIndex = FMath::RandRange(0, ActionFinishedTexts.Num() - 1);
	const FText ResultText = ActionFinishedTexts[RandomIndex];
	ActionFinishedWgt->SetActionFinishedText(ResultText);
	ActionFinishedWgt->SetOuterBorderColorGreen();
	ActionFinishedWgt->AddToViewport();
}
